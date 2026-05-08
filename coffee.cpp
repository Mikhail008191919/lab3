#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>

using namespace std;

int main() {
    double T0, Tsr, r, dt, t_end;

    cout << "Введите начальную температуру кофе (C): ";
    cin >> T0;
    cout << "Введите температуру среды (C): ";
    cin >> Tsr;
    cout << "Введите коэффициент остывания r: ";
    cin >> r;
    cout << "Введите шаг по времени dt (мин): ";
    cin >> dt;
    cout << "Введите конечное время t_end (мин): ";
    cin >> t_end;

    vector<double> t_vals, T_vals;

    // Моделирование остывания
    double T = T0;
    for (double t = 0; t <= t_end + dt/2; t += dt) {
        t_vals.push_back(t);
        T_vals.push_back(T);
        T = T - r * (T - Tsr) * dt;
    }

    int n = t_vals.size();

    // Таблица
    cout << fixed << setprecision(2);
    cout << "\n=== Таблица зависимости температуры от времени ===" << endl;
    cout << "+-----------+-----------+" << endl;
    cout << "| Время (t) | Темп. (T) |" << endl;
    cout << "+-----------+-----------+" << endl;
    for (int i = 0; i < n; ++i) {
        cout << "| " << setw(9) << t_vals[i] << " | " << setw(9) << T_vals[i] << " |" << endl;
    }
    cout << "+-----------+-----------+" << endl;

    // Суммы для МНК
    double sum_x = 0, sum_y = 0, sum_xy = 0, sum_x2 = 0;
    for (int i = 0; i < n; ++i) {
        double x = t_vals[i];
        double y = T_vals[i];
        sum_x += x;
        sum_y += y;
        sum_xy += x * y;
        sum_x2 += x * x;
    }

    // Коэффициенты прямой y = a*x + b
    double a = (n * sum_xy - sum_x * sum_y) / (n * sum_x2 - sum_x * sum_x);
    double b = (sum_y - a * sum_x) / n;

    // Коэффициент корреляции
    double mean_y = sum_y / n;
    double num = 0, den1 = 0, den2 = 0;
    for (int i = 0; i < n; ++i) {
        num += (t_vals[i] - sum_x/n) * (T_vals[i] - mean_y);
        den1 += (t_vals[i] - sum_x/n) * (t_vals[i] - sum_x/n);
        den2 += (T_vals[i] - mean_y) * (T_vals[i] - mean_y);
    }
    double R = num / sqrt(den1 * den2);
    double R2 = R * R;

    // Вывод результатов
    cout << "\n=== Результаты анализа ===" << endl;
    cout << "Уравнение прямой: y = " << a << " * x + " << b << endl;
    cout << "Коэффициент корреляции: " << R << endl;
    cout << "Коэффициент детерминации (R^2): " << R2 << endl;

    return 0;
}
