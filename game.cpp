#include <iostream>
using namespace std;

int main() {
    int n, m;
    cout << "Введите n и m: ";
    cin >> n >> m;

    int a[100];
    cout << "Введите " << n << " чисел: ";
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int pref[101];
    pref[0] = 0;
    for (int i = 0; i < n; i++) {
        pref[i + 1] = pref[i] + a[i];
    }

    int score_pavel = 0;
    int score_vika = 0;
    int pos = 0;
    int turn = 0;
    int last_pavel = -1;
    int last_vika = -1;

    while (pos < n) {
        int best_sum = -1000000;
        int best_k = 1;
        int limit = m;
        if (pos + limit > n) {
            limit = n - pos;
        }

        for (int k = 1; k <= limit; k++) {
            if (turn == 0 && k == last_pavel) continue;
            if (turn == 1 && k == last_vika) continue;

            int cur = pref[pos + k] - pref[pos];
            if (cur > best_sum) {
                best_sum = cur;
                best_k = k;
            }
        }

        if (turn == 0) {
            score_pavel += best_sum;
            last_pavel = best_k;
        } else {
            score_vika += best_sum;
            last_vika = best_k;
        }

        pos += best_k;
        turn = 1 - turn;
    }

    if (score_pavel > score_vika) {
        cout << 1 << endl;
    } else {
        cout << 0 << endl;
    }

    return 0;
}
