#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

vector<long long> sequence;
vector<long long> coefficients;
vector<long long> segmentTree;

long long QuerySegmentTree(long long left, long long right, int treeDepth) {
    long long result = 0;
    left += (1 << treeDepth) - 1;
    right += (1 << treeDepth) - 1;

    while (left <= right) {
        if (left % 2 == 1) result += segmentTree[left];
        if (right % 2 == 0) result += segmentTree[right];
        left = (left + 1) >> 1;
        right = (right - 1) >> 1;
    }
    return result;
}

void UpdateSegmentTree(int index, int value, int treeDepth) {
    index += (1 << treeDepth) - 1;
    while (index > 0) {
        segmentTree[index] += value;
        index >>= 1;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, k;
    cin >> n >> k;
    sequence.resize(n);
    coefficients.resize(n, 1); // Initial permutation count for k=1

    for (auto &val : sequence) cin >> val;

    int treeHeight = ceil(log2(n));
    segmentTree.assign(1 << (treeHeight + 1), 0); // 2^height+1 - 1 nodes

    for (long long permutation = 2; permutation <= k; ++permutation) {
        fill(segmentTree.begin(), segmentTree.end(), 0);

        for (int i = 0; i < n; ++i) {
            long long current = sequence[i];
            long long newVal = QuerySegmentTree(current, n, treeHeight) % 1'000'000'000;
            UpdateSegmentTree(current, coefficients[current - 1], treeHeight);
            coefficients[current - 1] = newVal;
        }
    }

    long long sum = 0;
    for (auto &coef : coefficients) sum = (sum + coef) % 1'000'000'000;

    cout << sum << endl;
    return 0;
}
