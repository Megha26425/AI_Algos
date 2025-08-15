#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
using namespace std;

vector<vector<char>> ans;

bool dfs(unordered_map<char, vector<char>> &graph, char curr, char goal, vector<char> &path, unordered_set<char> &vis, unordered_set<char> &deadEnd) {
    if (deadEnd.count(curr)) {
        cout << "\nSkip dead end: " << curr << "\n";
        return false;
    }
    cout << "\nCurrent: " << curr << "\nPath: ";
    for (char c : path) cout << c << " ";
    cout << "\n";
    if (curr == goal) {
        cout << "\nGoal found\n";
        ans.push_back(path);
        return true;
    }
    vector<char> nei = graph[curr];
    sort(nei.begin(), nei.end());
    bool found = false;
    for (char n : nei) {
        if (!vis.count(n)) {
            cout << "\nAdding: " << n;
            vis.insert(n);
            path.push_back(n);
            if (dfs(graph, n, goal, path, vis, deadEnd)) {
                found = true;
                break;
            }
            path.pop_back();
            vis.erase(n);
        } else {
            cout << "\nAlready visited: " << n << "\n";
        }
    }
    if (!found) {
        cout << "\nMark dead end: " << curr << "\n";
        deadEnd.insert(curr);
    }
    return found;
}

int main() {
    unordered_map<char, vector<char>> graph{
        {'S', {'A', 'B'}}, {'A', {'D', 'B', 'S'}},
        {'B', {'A', 'C', 'S'}}, {'C', {'E', 'B'}},
        {'D', {'A', 'G'}}, {'E', {'C'}}, {'G', {'D'}}
    };
    vector<char> path = {'S'};
    unordered_set<char> vis = {'S'}, deadEnd;
    dfs(graph, 'S', 'G', path, vis, deadEnd);
    cout << "\n\nResults:\n";
    for (auto &p : ans) {
        for (char c : p) cout << c << " ";
        cout << "\n";
    }
}
