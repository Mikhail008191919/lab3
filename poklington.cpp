#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <climits>
using namespace std;

// Решето Эратосфена до 500
vector<int> sieve(int limit) {
    vector<bool> is_prime(limit + 1, true);
    vector<int> primes;
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= limit; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
            for (int j = i * i; j <= limit; j += i)
                is_prime[j] = false;
        }
    }
    return primes;
}

// Проверка простоты перебором делителей
bool is_prime_simple(int n) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (int i = 3; i * i <= n; i += 2)
        if (n % i == 0) return false;
    return true;
}

int main() {
    srand(time(0));

    int bits;
    cout << "Введите разрядность числа (1..10): ";
    cin >> bits;

    if (bits < 1 || bits > 10) {
        cout << "Ошибка: разрядность должна быть от 1 до 10." << endl;
        return 1;
    }

    // Границы диапазона
    int min_val = 1;
    for (int i = 1; i < bits; ++i) min_val *= 10;   // 10^(bits-1)
    int max_val = (bits == 10) ? INT_MAX : min_val * 10 - 1;

    // Таблица простых до 500 (для демонстрации решета)
    vector<int> primes = sieve(500);
    cout << "Простые до 500: ";
    for (int p : primes) cout << p << " ";
    cout << "\n\n";

    cout << "+-----+------------+--------+----------+\n";
    cout << "|  №  |   Число    | Тест   | Отверг.  |\n";
    cout << "+-----+------------+--------+----------+\n";

    for (int i = 1; i <= 10; ++i) {
        int rejected = 0;
        int n;
        bool found = false;

        // Генерируем, пока не найдём простое
        while (!found) {
            n = min_val + rand() % (max_val - min_val + 1);
            if (!is_prime_simple(n)) {
                rejected++;   // отвергли составное
            } else {
                found = true; // нашли простое
            }
        }

        // Дополнительная проверка (упрощённо: повторная проверка)
        bool confirmed = is_prime_simple(n); // в реальном тесте с t=2

        cout << "|  " << i << "  | " << n << "       | "
             << (confirmed ? "true " : "false") << "   | "
             << rejected << "        |\n";
        cout << "+-----+------------+--------+----------+\n";
    }

    return 0;
}
