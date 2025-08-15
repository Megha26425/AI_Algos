#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <climits>
using namespace std;

struct NodeInfo {
    int fCost;
    int gCost;
    char id;
    vector<char> path;
    bool operator>(const NodeInfo &o) const { return fCost > o.fCost; }
};

pair<vector<char>, int> aStar(unordered_map<char, vector<pair<char, int>>> &graph,
                              unordered_map<char, int> &h,
                              char start, char goal) {
    priority_queue<NodeInfo, vector<NodeInfo>, greater<NodeInfo>> pq;
    pq.push({h[start], 0, start, {start}});
    unordered_set<char> visited;
    while (!pq.empty()) {
        auto curr = pq.top();
        pq.pop();
        cout << "\nCurr node: " << curr.id << "\nPath: ";
        for (char c : curr.path) cout << c << " ";
        cout << "\nCurr g: " << curr.gCost << ", f: " << curr.fCost << endl;
        if (curr.id == goal) {
            cout << "\nGoal found\n";
            return {curr.path, curr.gCost};
        }
        if (visited.count(curr.id)) {
            cout << curr.id << " already visited.\n";
            continue;
        }
        visited.insert(curr.id);
        for (auto &nb : graph[curr.id]) {
            if (!visited.count(nb.first)) {
                int newG = curr.gCost + nb.second;
                int newF = newG + h[nb.first];
                auto newPath = curr.path;
                newPath.push_back(nb.first);
                cout << "Adding neighbor: " << nb.first
                     << ", edge cost: " << nb.second
                     << ", new g: " << newG
                     << ", heuristic: " << h[nb.first]
                     << ", new f: " << newF << endl;
                pq.push({newF, newG, nb.first, newPath});
            } else {
                cout << nb.first << " already visited.\n";
            }
        }
    }
    cout << "No path found\n";
    return {{}, INT_MAX};
}

int main() {
    unordered_map<char, vector<pair<char, int>>> graph = {
        {'S', {{'A', 3}, {'B', 5}}}, {'A', {{'D', 3}, {'B', 4}}},
        {'B', {{'A', 4}, {'C', 4}}}, {'C', {{'E', 6}}},
        {'D', {{'A', 3}, {'G', 5}}}, {'E', {{'C', 6}}}, {'G', {{'D', 5}}}
    };
    unordered_map<char, int> heuristic = {
        {'S', 10}, {'A', 7}, {'B', 6}, {'C', 7},
        {'D', 5}, {'E', 6}, {'G', 0}
    };
    auto [path, cost] = aStar(graph, heuristic, 'S', 'G');
    if (!path.empty()) {
        cout << "\nPath: ";
        for (char c : path) cout << c << " ";
        cout << "\nCost: " << cost << "\n";
    } else {
        cout << "\nNo valid path\n";
    }
}
