#include <iostream>
#include <vector>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string str;
    std::cin >> str;
    int length = str.size();
    int min_diff = length;

    std::vector<int> prev_occurrence('Z' - 'A' + 1, -1);

    auto adjust_diff = [&](int idx, std::vector<int>& prev, std::string& s) {
        int current = s[idx] - 'A';
        for (int i = 0; i < prev.size(); i++) {
            if (i == current || prev[i] == -1) continue;
            min_diff = std::min(min_diff, idx - prev[i]);
        }
        prev[current] = idx;
    };

    for (int i = 0; i < length; i++) {
        if (str[i] == '*') continue;
        adjust_diff(i, prev_occurrence, str);
    }

    std::cout << length - min_diff + 1;
    return 0;
}