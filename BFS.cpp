#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <algorithm>
using namespace std;

void bfsSearch(unordered_map<char, vector<char>> &graph, char start, char goal) {
    queue<pair<char, vector<char>>> q;
    q.push({start, {start}});
    bool found = false;
    while (!q.empty()) {
        int count = q.size();
        vector<vector<char>> foundPaths;
        for (int i = 0; i < count; i++) {
            auto [node, path] = q.front();
            q.pop();
            if (node == goal) {
                found = true;
                foundPaths.push_back(path);
                continue;
            }
            if (!found) {
                for (char n : graph[node]) {
                    if (find(path.begin(), path.end(), n) == path.end()) {
                        auto newPath = path;
                        newPath.push_back(n);
                        q.push({n, newPath});
                    }
                }
            }
        }
        if (found) {
            for (auto &p : foundPaths) {
                for (char c : p) cout << c << " ";
                cout << "\n";
            }
            break;
        }
    }
}

int main() {
    unordered_map<char, vector<char>> graph{
        {'S', {'A', 'B'}}, {'A', {'D', 'B', 'S'}},
        {'B', {'A', 'C', 'S'}}, {'C', {'E', 'B'}},
        {'D', {'A', 'G'}}, {'E', {'C'}}, {'G', {'D'}}
    };
    bfsSearch(graph, 'S', 'G');
}
