#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

const int MAX_NODES = 100001;

vector<int> adjacencyList[MAX_NODES];
int inDegree[MAX_NODES], nodeWeight[MAX_NODES];

int totalNodes, edges, kthElement;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> totalNodes >> edges >> kthElement;
    for (int i = 1; i <= totalNodes; ++i) {
        cin >> nodeWeight[i];
    }
    for (int i = 0; i < edges; ++i) {
        int fromNode, toNode;
        cin >> fromNode >> toNode;
        adjacencyList[toNode].push_back(fromNode);
        inDegree[fromNode]++;
    }

    stack<int> zeroInDegreeNodes;
    for (int i = 1; i <= totalNodes; ++i) {
        if (inDegree[i] == 0) zeroInDegreeNodes.push(i);
    }

    while (!zeroInDegreeNodes.empty()) {
        int currentNode = zeroInDegreeNodes.top();
        zeroInDegreeNodes.pop();

        for (auto adjacentNode : adjacencyList[currentNode]) {
            inDegree[adjacentNode]--;
            nodeWeight[adjacentNode] = max(nodeWeight[adjacentNode], nodeWeight[currentNode]);
            if (inDegree[adjacentNode] == 0) zeroInDegreeNodes.push(adjacentNode);
        }
    }

    nth_element(nodeWeight + 1, nodeWeight + kthElement, nodeWeight + totalNodes + 1);
    cout << nodeWeight[kthElement];
}