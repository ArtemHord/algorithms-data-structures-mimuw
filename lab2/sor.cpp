#include <iostream>

using namespace std;

const int N = 1000;
const int MOD = 1000000000;
const int L = 0;
const int R = 1;

int n, a[N], T[N][N][2];

int per(int i, int j, bool side) {

    if (i == j) return 1;

    int s = side ? R : L;

    int& p = T[i][j][s];

    if (p != -1) return p;

    p = 0;
    if (s == R) {
        if (a[j] > a[j - 1]) p += per(i, j - 1, R);
        if (j > i + 1 && a[j] > a[i]) p += per(i, j - 1, L);
    } else {
        if (a[i] < a[i + 1]) p += per(i + 1, j, L);
        if (j > i + 1 && a[i] < a[j]) p += per(i + 1, j, R);
    }

    p %= MOD;
    return p;
}

int main() {
    ios_base::sync_with_stdio(0);
    cout.tie();

    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            T[i][j][0] = -1;
            T[i][j][1] = -1;
        }
    }

    if (n == 1) {
        cout << 1;
        return 0;
    }

    int res = (per(0, n - 1, L) + per(0, n - 1, R)) % MOD;

    cout << res;
}