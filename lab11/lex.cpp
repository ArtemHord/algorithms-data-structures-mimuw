#include <iostream>
#include <string>

using namespace std;

int compareSubstrings(const string& s, int a, int b, int c, int d) {
    int length = min(b - a, d - c);
    for (int i = 0; i <= length; ++i) {
        if (s[a + i - 1] < s[c + i - 1]) return -1;
        if (s[a + i - 1] > s[c + i - 1]) return 1;
    }
    if (b - a < d - c) return -1;
    if (b - a > d - c) return 1;
    return 0;
}

int main() {
    int n, m;
    cin >> n >> m;
    string s;
    cin >> s;

    for (int i = 0; i < m; ++i) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        int result = compareSubstrings(s, a, b, c, d);
        if (result < 0) cout << "<" << endl;
        else if (result > 0) cout << ">" << endl;
        else cout << "=" << endl;
    }

    return 0;
}