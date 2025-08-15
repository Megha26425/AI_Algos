
#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
using namespace std;

vector<vector<char>> ans;

void dls(unordered_map<char, vector<char>> &graph, char curr, char goal, int limit, vector<char> &path, unordered_set<char> &vis) {
    cout << "\nChecking: " << curr << "\nPath: ";
    for (char c : path) cout << c << " ";
    cout << "\n";
    if (curr == goal) {
        cout << "\nGoal found\n";
        ans.push_back(path);
        return;
    }
    if (limit <= 0) return;
    vector<char> nei = graph[curr];
    sort(nei.begin(), nei.end());
    for (char n : nei) {
        if (!vis.count(n)) {
            cout << "\nAdding: " << n;
            vis.insert(n);
            path.push_back(n);
            dls(graph, n, goal, limit - 1, path, vis);
            path.pop_back();
            vis.erase(n);
        } else {
            cout << "\nAlready in path: " << n << "\n";
        }
    }
}

void iddfs(unordered_map<char, vector<char>> &graph, char start, char goal) {
    int depth = 0;
    while (true) {
        vector<char> path = {start};
        unordered_set<char> vis = {start};
        cout << "\nDepth limit: " << depth << "\n";
        dls(graph, start, goal, depth, path, vis);
        if (!ans.empty()) break;
        depth++;
    }
}

int main() {
    unordered_map<char, vector<char>> graph{
        {'S', {'A', 'B'}}, {'A', {'D', 'B', 'S'}},
        {'B', {'A', 'C', 'S'}}, {'C', {'E', 'B'}},
        {'D', {'A', 'G'}}, {'E', {'C'}}, {'G', {'D'}}
    };
    iddfs(graph, 'S', 'G');
    cout << "\n\nResults:\n";
    for (auto &p : ans) {
        for (char c : p) cout << c << " ";
        cout << "\n";
    }
}

