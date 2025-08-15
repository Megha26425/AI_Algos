#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
using namespace std;

vector<vector<char>> ans;

void bfsLevelGlobalVisited(unordered_map<char, vector<char>> &graph, char start, char goal) {
    queue<vector<char>> q;
    unordered_set<char> visited;
    q.push({start});
    visited.insert(start);
    while (!q.empty()) {
        int size = q.size();
        for (int i = 0; i < size; i++) {
            auto path = q.front();
            q.pop();
            char node = path.back();
            cout << "\nChecking: " << node << "\nPath: ";
            for (char c : path) cout << c << " ";
            cout << "\n";
            if (node == goal) {
                cout << "\nGoal found\n";
                ans.push_back(path);
                return;
            }
            for (char n : graph[node]) {
                if (!visited.count(n)) {
                    cout << "\nAdding: " << n;
                    visited.insert(n);
                    auto newPath = path;
                    newPath.push_back(n);
                    q.push(newPath);
                } else {
                    cout << "\nAlready visited: " << n << "\n";
                }
            }
        }
    }
}

int main() {
    unordered_map<char, vector<char>> graph{
        {'S', {'A', 'B'}}, {'A', {'D', 'B', 'S'}},
        {'B', {'A', 'C', 'S'}}, {'C', {'E', 'B'}},
        {'D', {'A', 'G'}}, {'E', {'C'}}, {'G', {'D'}}
    };
    bfsLevelGlobalVisited(graph, 'S', 'G');
    cout << "\n\nResults dawg:\n";
    for (auto &p : ans) {
        for (char c : p) cout << c << " ";
        cout << "\n";
    }
    
}
