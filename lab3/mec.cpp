#include <iostream>
#include <vector>
#include <set>

using namespace std;

int main() {
    int n, m;
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    cin >> n >> m;
    vector<long long> v(n, 0);

    for (int i = 0; i < m; i++) {
        int k;
        for (int j = 0; j < n / 2; j++) {
            cin >> k;
            v[k - 1] |= (1LL << i);
        }
        for (int j = 0; j < n / 2; j++) {
            cin >> k; // 
        }
    }

    set<long long> s;
    for (int i = 0; i < n; i++) {
        s.insert(v[i]);
    }

    cout << (s.size() == n ? "TAK" : "NIE") << endl;
    return 0;
}