#include <iostream>
using namespace std;

int gcd(int a, int b) {
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int main() {
    int a, b;
    cout << "Введите a и b (1..10): ";
    cin >> a >> b;

    if (b == 1) {
        cout << "infinity" << endl;
        return 0;
    }

    double sum = 0.0;
    double term = 1.0;
    for (int n = 1; n <= 100; ++n) {
        double num = 1.0;
        double den = 1.0;
        for (int i = 0; i < a; ++i) num *= n;
        for (int i = 0; i < n; ++i) den *= b;
        term = num / den;
        sum += term;
        if (term < 0.000001) break;
    }

    int num = sum * 10000 + 0.5;
    int den = 10000;
    int g = gcd(num, den);
    num /= g;
    den /= g;

    cout << num << "/" << den << endl;
    return 0;
}
