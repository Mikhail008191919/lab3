#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    double x_start, x_end, dx;

    cout << "Введите X начальное: ";
    cin >> x_start;
    cout << "Введите X конечное: ";
    cin >> x_end;
    cout << "Введите шаг dx: ";
    cin >> dx;

    cout << fixed;
    cout.precision(4);

    cout << "+-----------+-----------+" << endl;
    cout << "|     X     |     Y     |" << endl;
    cout << "+-----------+-----------+" << endl;

    for (double x = x_start; x <= x_end + dx / 2; x += dx) {
        if (x <= 0) {
            continue;  // Пропускаем X, для которых логарифм не определён
        }
        double y = log2(x) / 2.0;
        cout << "| " << setw(9) << x << " | " << setw(9) << y << " |" << endl;
    }

    cout << "+-----------+-----------+" << endl;

    return 0;
}
