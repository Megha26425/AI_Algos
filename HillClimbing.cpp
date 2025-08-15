#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

bool hillDFS(unordered_map<char, vector<pair<char, int>>> &graph,
             unordered_map<char, int> &heuristic,
             char node, char goal,
             vector<char> &route)
{
    route.push_back(node);
    if (node == goal) return true;

    vector<pair<char, int>> nbrs = graph[node];
    sort(nbrs.begin(), nbrs.end(),
         [&](auto &a, auto &b) {
             return heuristic[a.first] < heuristic[b.first];
         });

    for (auto &nb : nbrs) {
        if (hillDFS(graph, heuristic, nb.first, goal, route)) return true;
    }
    route.pop_back();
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
    vector<char> route;
    if (hillDFS(graph, heuristic, 'S', 'G', route)) {
        cout << "Path found: ";
        for (char c : route) cout << c << " ";
        cout << endl;
    } else {
        cout << "Goal not reachable." << endl;
    }
}
