#include <bits/stdc++.h>

using namespace std;

vector<long long> prices;

int n, m;

long long calculateRes(const vector<long long>& prices, int k) {
    vector<long long> Rk(prices.end() - k, prices.end());
    vector<long long> Lk(prices.begin(), prices.end() - k);
    long long sumRk = accumulate(Rk.begin(), Rk.end(), 0LL);

    if (sumRk % 2 == 1) {
        return sumRk;
    } else {
        long long res = -1;
        for (long long l : Lk) {
            for (long long r : Rk) {
                long long sumX = sumRk + l - r;
                if (sumX % 2 == 1) {
                    res = max(res, sumX);
                }
            }
        }
        return res;
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> n;
    prices.resize(n);
    for (int i = 0; i < n; i++) {
        cin >> prices[i];
    }
    cin >> m;
    for (int i = 0; i < m; i++) {
        int k;
        cin >> k;
        cout << calculateRes(prices,k) << '\n';
    }

    return 0;
}