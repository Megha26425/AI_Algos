#include <iostream>
#include <vector>
#include <unordered_map>
#include <climits>
#include <algorithm>
using namespace std;

int bmsRecursive(unordered_map<char, vector<pair<char, int>>> &graph,
                 char node, char goal,
                 vector<char> &route, int cost)
{
    if (node == goal) {
        cout << "Path found: ";
        for (char c : route) cout << c << " ";
        cout << "| Distance: " << cost << endl;
        return cost;
    }
    int best = INT_MAX;
    for (auto &nb : graph[node]) {
        if (find(route.begin(), route.end(), nb.first) == route.end()) {
            route.push_back(nb.first);
            best = min(best, bmsRecursive(graph, nb.first, goal, route, cost + nb.second));
            route.pop_back();
        }
    }
    return best;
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
    vector<char> route = {'S'};
    int ans = bmsRecursive(graph, 'S', 'G', route, 0);
    if (ans == INT_MAX)
        cout << "Goal not reachable." << endl;
    else
        cout << "Smallest path distance (oracle): " << ans << endl;
}
