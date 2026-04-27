#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <limits>

using namespace std;

constexpr int MAX_NODES = 200000;
constexpr int MAX_DISTANCE = numeric_limits<int>::max();

struct Coordinate {
    int x, y;
};

using Node = pair<int, Coordinate>;
using Edge = pair<int, int>;

vector<Node> nodes;
vector<Edge> graph[MAX_NODES];

int computeDistance(const Coordinate& c1, const Coordinate& c2) {
    return min(abs(c1.x - c2.x), abs(c1.y - c2.y));
}

int shortestPath(int source, int target, int totalNodes) {
    vector<int> distances(totalNodes, MAX_DISTANCE);
    priority_queue<Edge, vector<Edge>, greater<>> pq;

    pq.emplace(0, source);
    distances[source] = 0;

    while (!pq.empty()) {
        auto [dist, u] = pq.top();
        pq.pop();

        if (dist > distances[u]) continue;

        for (auto& [weight, v] : graph[u]) {
            int newDist = dist + weight;
            if (newDist < distances[v]) {
                distances[v] = newDist;
                pq.emplace(newDist, v);
            }
        }
    }

    return distances[target];
}

void connectNodes(vector<Node>& nodeList, bool sortByX) {
    if (sortByX) {
        sort(nodeList.begin(), nodeList.end(), [](const Node& a, const Node& b) {
            return a.second.x < b.second.x;
        });
    } else {
        sort(nodeList.begin(), nodeList.end(), [](const Node& a, const Node& b) {
            return a.second.y < b.second.y;
        });
    }

    for (int i = 0; i < nodeList.size() - 1; ++i) {
        int dist = computeDistance(nodeList[i].second, nodeList[i + 1].second);
        graph[nodeList[i].first].emplace_back(dist, nodeList[i + 1].first);
        graph[nodeList[i + 1].first].emplace_back(dist, nodeList[i].first);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int numNodes;
    cin >> numNodes;

    int xCoord, yCoord;
    for (int i = 0; i < numNodes; ++i) {
        cin >> xCoord >> yCoord;
        nodes.emplace_back(i, Coordinate{xCoord, yCoord});
    }

    connectNodes(nodes, true);
    connectNodes(nodes, false);

    cout << shortestPath(0, numNodes - 1, numNodes) << '\n';

    return 0;
}