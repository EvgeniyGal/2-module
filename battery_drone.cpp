#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
#include <string>
#include <windows.h>

using namespace std;

// Увімкнути UTF-8 у консолі Windows (щоб кирилиця відображалась коректно)
void setupConsoleUtf8() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}

struct BatteryType {
    string name;
    double fullVoltage;   // Напруга повного заряду (В)
    double emptyVoltage;  // Напруга розряду / мінімум (В)
};

const BatteryType BATTERY_TYPES[] = {
    {"LiPo 1S",  4.20,  3.00},
    {"LiPo 2S",  8.40,  6.00},
    {"LiPo 3S", 12.60,  9.00},
    {"LiPo 4S", 16.80, 12.00},
    {"LiPo 5S", 21.00, 15.00},
    {"LiPo 6S", 25.20, 18.00},
    {"Li-Ion 1S", 4.20, 3.00},
    {"Li-Ion 2S", 8.40, 6.00},
    {"NiMH 6-cell", 8.40, 6.00},
    {"Власний тип", 0.0, 0.0}
};

const int BATTERY_COUNT = sizeof(BATTERY_TYPES) / sizeof(BATTERY_TYPES[0]);

// Очищення потоку після некоректного вводу
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Зчитування цілого числа в діапазоні [minVal, maxVal]
int readInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minVal && value <= maxVal) {
                return value;
            }
            cout << "Помилка: введіть ціле число від " << minVal
                 << " до " << maxVal << "." << endl;
        } else {
            cout << "Помилка: очікується ціле число." << endl;
            clearInput();
        }
    }
}

// Зчитування додатного дійсного числа (строго > 0)
double readPositiveDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value > 0.0) {
                return value;
            }
            cout << "Помилка: значення повинно бути більшим за нуль." << endl;
        } else {
            cout << "Помилка: очікується число." << endl;
            clearInput();
        }
    }
}

// Зчитування напруги в допустимому діапазоні батареї
double readVoltage(const string& prompt, double emptyV, double fullV) {
    double value;
    // Допускаємо невеликий запас (±5%) для похибки вимірювання
    double minAllowed = emptyV * 0.95;
    double maxAllowed = fullV * 1.05;

    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minAllowed && value <= maxAllowed) {
                return value;
            }
            cout << "Помилка: напруга повинна бути в межах "
                 << fixed << setprecision(2)
                 << minAllowed << "–" << maxAllowed << " В"
                 << " (для обраного типу батареї)." << endl;
            cout.unsetf(ios::fixed);
        } else {
            cout << "Помилка: очікується число." << endl;
            clearInput();
        }
    }
}

void printBatteryMenu() {
    cout << "Оберіть тип батареї:" << endl;
    for (int i = 0; i < BATTERY_COUNT; i++) {
        cout << "  " << (i + 1) << ". " << BATTERY_TYPES[i].name;
        if (BATTERY_TYPES[i].fullVoltage > 0.0) {
            cout << " (повний заряд: "
                 << fixed << setprecision(1)
                 << BATTERY_TYPES[i].fullVoltage << " В, мінімум: "
                 << BATTERY_TYPES[i].emptyVoltage << " В)";
            cout.unsetf(ios::fixed);
        }
        cout << endl;
    }
}

int main() {
    setupConsoleUtf8();

    cout << "=== Розрахунок заряду батареї та часу польоту дрона ===" << endl;
    cout << endl;

    // --- Вибір типу батареї ---
    printBatteryMenu();
    int choice = readInt("Ваш вибір: ", 1, BATTERY_COUNT);
    BatteryType battery = BATTERY_TYPES[choice - 1];

    double fullVoltage;
    double emptyVoltage;

    if (battery.fullVoltage == 0.0) {
        // Власний тип — користувач вводить межі напруги
        cout << endl;
        cout << "Налаштування власного типу батареї:" << endl;
        fullVoltage = readPositiveDouble("Введіть напругу повного заряду (В): ");
        emptyVoltage = readPositiveDouble("Введіть мінімальну напругу (В): ");

        while (emptyVoltage >= fullVoltage) {
            cout << "Помилка: мінімальна напруга повинна бути меншою "
                 << "за напругу повного заряду." << endl;
            emptyVoltage = readPositiveDouble("Введіть мінімальну напругу (В): ");
        }
        battery.name = "Власний тип";
    } else {
        fullVoltage = battery.fullVoltage;
        emptyVoltage = battery.emptyVoltage;
    }

    cout << endl;
    cout << "Обрано: " << battery.name
         << " [" << fixed << setprecision(1)
         << emptyVoltage << "–" << fullVoltage << " В]" << endl;
    cout.unsetf(ios::fixed);
    cout << endl;

    // --- Введення параметрів з перевіркою ---
    double currentVoltage = readVoltage(
        "Введіть поточну напругу батареї (В): ",
        emptyVoltage,
        fullVoltage
    );

    double capacityMah = readPositiveDouble(
        "Введіть ємність батареї (мА·год): "
    );

    double avgCurrentMa = readPositiveDouble(
        "Введіть середнє споживання струму дроном (мА): "
    );

    // --- Розрахунки ---
    // Лінійна апроксимація SoC між empty і full
    double chargePercent =
        ((currentVoltage - emptyVoltage) / (fullVoltage - emptyVoltage)) * 100.0;

    if (chargePercent > 100.0) {
        chargePercent = 100.0;
    }
    if (chargePercent < 0.0) {
        chargePercent = 0.0;
    }

    double remainingCapacity = capacityMah * (chargePercent / 100.0);

    double flightTimeHours = remainingCapacity / avgCurrentMa;
    int hours = static_cast<int>(flightTimeHours);
    int minutes = static_cast<int>(round((flightTimeHours - hours) * 60.0));

    if (minutes == 60) {
        hours += 1;
        minutes = 0;
    }

    // --- Вивід результатів ---
    cout << endl;
    cout << "-------------------- Результати --------------------" << endl;
    cout << "Тип батареї:                 " << battery.name << endl;
    cout << fixed << setprecision(1);
    cout << "Поточна напруга:             " << currentVoltage << " В" << endl;
    cout << "Відсоток заряду акумулятора: " << chargePercent << " %" << endl;
    cout << "Залишок ємності:             " << remainingCapacity << " мА·год" << endl;
    cout << "Приблизний час роботи дрона: " << hours << " год "
         << minutes << " хв" << endl;
    cout << "----------------------------------------------------" << endl;

    return 0;
}
