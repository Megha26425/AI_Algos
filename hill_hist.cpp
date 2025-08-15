#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
using namespace std;

bool hillDFSVisited(unordered_map<char, vector<pair<char, int>>> &graph,
                    unordered_map<char, int> &heuristic,
                    char node, char goal,
                    unordered_set<char> &visited,
                    vector<char> &path)
{
    path.push_back(node);
    if (node == goal) return true;
    visited.insert(node);

    vector<pair<char, int>> nbrs = graph[node];
    sort(nbrs.begin(), nbrs.end(),
         [&](auto &a, auto &b) {
             return heuristic[a.first] < heuristic[b.first];
         });

    for (auto &nb : nbrs) {
        if (!visited.count(nb.first)) {
            if (hillDFSVisited(graph, heuristic, nb.first, goal, visited, path)) return true;
        }
    }
    path.pop_back();
    return false;
}

int main() {
    unordered_map<char, vector<pair<char, int>>> graph{
        {'S', {{'A', 3}, {'B', 5}}},
        {'A', {{'D', 3}, {'B', 4}, {'S', 3}}},
        {'B', {{'A', 4}, {'C', 4}, {'S', 5}}},
        {'C', {{'E', 6}, {'B', 6}}},
        {'D', {{'A', 3}, {'G', 5}}},
        {'E', {{'C', 6}}},
        {'G', {{'D', 5}}}
    };
    unordered_map<char, int> heuristic{
        {'S', 10}, {'A', 7}, {'B', 6},
        {'C', 7}, {'D', 5}, {'E', 6}, {'G', 0}
    };
    unordered_set<char> visited;
    vector<char> path;
    if (hillDFSVisited(graph, heuristic, 'S', 'G', visited, path)) {
        cout << "Path found: ";
        for (char c : path) cout << c << " ";
        cout << endl;
    } else {
        cout << "Goal not reachable." << endl;
    }
}

