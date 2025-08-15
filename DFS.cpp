
#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
using namespace std;

bool dfsRec(unordered_map<char, vector<char>> &graph, char node, char goal, vector<char> &path, unordered_set<char> &vis) {
    if (node == goal) {
        for (char c : path) cout << c << " ";
        cout << "\n";
        return true;
    }
    vector<char> nei = graph[node];
    sort(nei.begin(), nei.end());
    for (char n : nei) {
        if (!vis.count(n)) {
            vis.insert(n);
            path.push_back(n);
            if (dfsRec(graph, n, goal, path, vis)) return true;
            path.pop_back();
            vis.erase(n);
        }
    }
    return false;
}

void dfsSearch(unordered_map<char, vector<char>> &graph, char start, char goal) {
    vector<char> path = {start};
    unordered_set<char> vis = {start};
    dfsRec(graph, start, goal, path, vis);
}

int main() {
    unordered_map<char, vector<char>> graph{
        {'S', {'A', 'B'}}, {'A', {'D', 'B', 'S'}},
        {'B', {'A', 'C', 'S'}}, {'C', {'E', 'B'}},
        {'D', {'A', 'G'}}, {'E', {'C'}}, {'G', {'D'}}
    };
    dfsSearch(graph, 'S', 'G');
}
