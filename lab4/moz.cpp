#include <bits/stdc++.h>

using namespace std;

#define MOD 1000000000

int n, k;

struct query {
    int number;
    int q;
    int result;
};

// 8 5
// 2 3 7 8 6 4 1 5
int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    cin >> n >> k;

    vector<query> queries;
    queries.resize(n);
    for (int i = 0; i < n; i++) {
        queries[i].number = i;
        cin >> queries[i].q;
    } // (0, 2, 0) (1, 3, 0) (2, 7, 0) ...

    sort(queries.begin(), queries.end(), [](query const& q1, query const& q2){
        return q1.q < q2.q;
    }); // (7, 1, 0) (1, 2, 0), (2, 3, 0), (6, 4, 0) ...

    vector<int> dp;
    dp.resize(k + 1);
    for (size_t i = 0; i <= k; i++) dp[i] = 1;

    /*
        1 1 1 1 1 1 1 1 1
        2 3 3 3 3 3 3 3 2
        5 8 9 9 9 9 9 8 5
        ...
    */
    int row = 1;
    for (query& query : queries) {
        while (row < query.q) {
            vector<int> next = dp;
            for (int j = 0; j <= k; j++) {
                if (j > 0) next[j] = (next[j] + dp[j - 1]) % MOD;
                if (j < k) next[j] = (next[j] + dp[j + 1]) % MOD;
            }
            dp = next;
            row++;
        }

        query.result = 0;
        for (auto it = dp.begin(); it != dp.end(); it++) {
            query.result = (query.result + *it) % MOD;
        }
    }

    sort(queries.begin(), queries.end(), [](query const& q1, query const& q2) {
        return q1.number < q2.number;
    });

    for (query& query : queries) {
        cout << query.result << " ";
    }
}