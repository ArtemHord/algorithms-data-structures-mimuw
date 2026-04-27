#include <iostream>
#include <vector>

using namespace std;

enum Color {
    Black, White, Grey
};

class Node {
public:
    int start = 0, end = 0, whiteCount = 0;
    Color color = Black;

    Node() = default;

    Node(int start, int end, int whiteCount, Color color)
            : start(start), end(end), whiteCount(whiteCount), color(color) {}

    int getMid() const {
        return (start + end) / 2;
    }

    bool isWithinRange(int queryStart, int queryEnd) const {
        return queryStart <= start && end <= queryEnd;
    }

    bool isOutsideRange(int queryStart, int queryEnd) const {
        return end < queryStart || queryEnd < start;
    }

    int getLength() const {
        return end - start + 1;
    }
};

class SegmentTree {
private:
    vector<Node> segments;
    int baseSize = 1;

    void buildTree() {
        segments.resize(baseSize << 1);
        segments[1] = Node(1, baseSize, 0, Black);
        for (int i = 2; i < baseSize << 1; ++i) {
            auto& parent = segments[i >> 1];
            if (i & 1) {
                segments[i] = Node(parent.getMid() + 1, parent.end, 0, Black);
            } else {
                segments[i] = Node(parent.start, parent.getMid(), 0, Black);
            }
        }
    }

public:
    SegmentTree(int size) {
        while (baseSize < size) baseSize <<= 1;
        buildTree();
    }

    void update(int idx, int start, int end, Color newColor) {
        auto& node = segments[idx];
        if (node.isWithinRange(start, end)) {
            node.color = newColor;
            node.whiteCount = (newColor == White) ? node.getLength() : 0;
            return;
        }
        if (node.isOutsideRange(start, end)) return;

        if (node.color != Grey) {
            auto propagateColor = node.color;
            segments[idx << 1].color = segments[(idx << 1) | 1].color = propagateColor;
            int childLength = segments[idx << 1].getLength();
            segments[idx << 1].whiteCount = segments[(idx << 1) | 1].whiteCount = (propagateColor == White) ? childLength : 0;
        }
        node.color = Grey;
        update(idx << 1, start, end, newColor);
        update((idx << 1) | 1, start, end, newColor);
        node.whiteCount = segments[idx << 1].whiteCount + segments[(idx << 1) | 1].whiteCount;
    }

    int queryWhiteCount() const {
        return segments[1].whiteCount;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    SegmentTree tree(n);

    for (int i = 0; i < m; ++i) {
        int start, end;
        char color;
        cin >> start >> end >> color;
        tree.update(1, start, end, color == 'B' ? White : Black);
        cout << tree.queryWhiteCount() << '\n';
    }

    return 0;
}
