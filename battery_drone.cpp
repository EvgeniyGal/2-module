#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main() {
    double currentVoltage;      // Поточна напруга батареї (В)
    double nominalVoltage;      // Номінальна напруга повністю зарядженої батареї (В)
    double capacityMah;         // Ємність батареї (мА·год)
    double avgCurrentMa;        // Середнє споживання струму дроном (мА)

    cout << "=== Розрахунок заряду батареї та часу польоту дрона ===" << endl;
    cout << endl;

    cout << "Введіть поточну напругу батареї (В): ";
    cin >> currentVoltage;

    cout << "Введіть номінальну напругу повністю зарядженої батареї (В): ";
    cin >> nominalVoltage;

    cout << "Введіть ємність батареї (мА·год): ";
    cin >> capacityMah;

    cout << "Введіть середнє споживання струму дроном (мА): ";
    cin >> avgCurrentMa;

    // Перевірка коректності введених даних
    if (nominalVoltage <= 0 || capacityMah <= 0 || avgCurrentMa <= 0) {
        cout << "Помилка: значення повинні бути більшими за нуль." << endl;
        return 1;
    }

    if (currentVoltage < 0) {
        cout << "Помилка: напруга не може бути від'ємною." << endl;
        return 1;
    }

    // Відсоток заряду: (U_поточна / U_номінальна) * 100
    double chargePercent = (currentVoltage / nominalVoltage) * 100.0;

    // Обмеження відсотка в межах 0–100%
    if (chargePercent > 100.0) {
        chargePercent = 100.0;
    }
    if (chargePercent < 0.0) {
        chargePercent = 0.0;
    }

    // Залишок ємності (мА·год)
    double remainingCapacity = capacityMah * (chargePercent / 100.0);

    // Приблизний час роботи (години та хвилини)
    double flightTimeHours = remainingCapacity / avgCurrentMa;
    int hours = static_cast<int>(flightTimeHours);
    int minutes = static_cast<int>(round((flightTimeHours - hours) * 60.0));

    // Якщо хвилини округлились до 60
    if (minutes == 60) {
        hours += 1;
        minutes = 0;
    }

    cout << endl;
    cout << "-------------------- Результати --------------------" << endl;
    cout << fixed << setprecision(1);
    cout << "Відсоток заряду акумулятора: " << chargePercent << " %" << endl;
    cout << "Залишок ємності:             " << remainingCapacity << " мА·год" << endl;
    cout << "Приблизний час роботи дрона: " << hours << " год "
         << minutes << " хв" << endl;
    cout << "----------------------------------------------------" << endl;

    return 0;
}
