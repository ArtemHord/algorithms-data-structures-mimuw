#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const int MAX_NODES = 500001;

vector<int> tree[MAX_NODES];
vector<int> paths[2][MAX_NODES];
int nodeDistances[2][MAX_NODES];
int treeDiameterEndpoints[2];
int n, depth;

void loadGraph() {
    cin >> n;
    depth = 0;
    while ((1 << depth) < n) depth++;

    for (int side = 0; side < 2; side++) {
        for (int node = 1; node <= n; node++) {
            paths[side][node].resize(depth);
        }
    }

    for (int edge = 1, u, v; edge <= n; edge++) {
        cin >> u >> v;
        if (u != -1) {
            tree[u].push_back(edge);
            tree[edge].push_back(u);
        }
        if (v != -1) {
            tree[v].push_back(edge);
            tree[edge].push_back(v);
        }
    }
}

int getFurthestNode(int startNode) {
    vector<int> distance(n + 1, -1);
    queue<pair<int, int>> q;
    q.emplace(startNode, 0);

    auto furthestPoint = startNode;
    int maxDistance = 0;

    while (!q.empty()) {
        auto [currentNode, currentDistance] = q.front();
        q.pop();

        distance[currentNode] = currentDistance;
        if (currentDistance > maxDistance) {
            maxDistance = currentDistance;
            furthestPoint = currentNode;
        }

        for (auto adjNode : tree[currentNode]) {
            if (distance[adjNode] == -1) {
                q.emplace(adjNode, currentDistance + 1);
            }
        }
    }

    return furthestPoint;
}

void computeDistances(int side) {
    fill_n(nodeDistances[side], n + 1, -1);
    queue<pair<int, int>> processingQueue;
    processingQueue.emplace(treeDiameterEndpoints[side], 0);

    for (int i = 0; i < depth; i++) {
        paths[side][treeDiameterEndpoints[side]][i] = treeDiameterEndpoints[side];
    }

    while (!processingQueue.empty()) {
        auto [node, dist] = processingQueue.front();
        processingQueue.pop();

        nodeDistances[side][node] = dist;
        for (auto adjNode : tree[node]) {
            if (nodeDistances[side][adjNode] == -1) {
                processingQueue.emplace(adjNode, dist + 1);
                paths[side][adjNode][0] = node;
            }
        }
    }
}

void setupJumps(int side) {
    for (int i = 1; i < depth; i++) {
        for (int node = 1; node <= n; node++) {
            paths[side][node][i] = paths[side][paths[side][node][i - 1]][i - 1];
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    loadGraph();

    for (int i = 0; i < 2; i++) {
        treeDiameterEndpoints[i] = getFurthestNode(i == 0 ? 1 : treeDiameterEndpoints[0]);
        computeDistances(i);
        setupJumps(i);
    }

    int queries;
    cin >> queries;
    while (queries--) {
        int node, dist;
        cin >> node >> dist;
        int side = nodeDistances[0][node] >= nodeDistances[1][node] ? 0 : 1;

        if (nodeDistances[side][node] < dist) {
            cout << "-1\n";
            continue;
        }

        for (int i = 0; dist; dist >>= 1, i++) {
            if (dist & 1) node = paths[side][node][i];
        }

        cout << node << '\n';
    }
}