#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

int bmsRecursive(unordered_map<char, vector<pair<char, int>>> &graph,
                 char node, char goal, vector<char> &route, int cost) {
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

int branchBoundHeuristic(unordered_map<char, vector<pair<char, int>>> &graph,
                         unordered_map<char, int> &h,
                         char start, char goal, int limit) {
    using State = pair<pair<int, int>, pair<char, vector<char>>>;
    priority_queue<State, vector<State>, greater<State>> pq;
    pq.push({{h[start], 0}, {start, {start}}});
    unordered_set<char> visited;
    while (!pq.empty()) {
        auto [costs, nodeData] = pq.top();
        auto [fCost, gCost] = costs;
        auto [node, path] = nodeData;
        pq.pop();
        if (gCost > limit) return -1;
        if (node == goal) {
            cout << "Path found: ";
            for (char c : path) cout << c << " ";
            cout << "| Distance: " << gCost << endl;
            return gCost;
        }
        visited.insert(node);
        for (auto &nb : graph[node]) {
            if (!visited.count(nb.first)) {
                int newG = gCost + nb.second;
                int newF = newG + h[nb.first];
                auto newPath = path;
                newPath.push_back(nb.first);
                pq.push({{newF, newG}, {nb.first, newPath}});
            }
        }
    }
    return -1;
}

int main() {
    unordered_map<char, vector<pair<char, int>>> graph = {
        {'S', {{'A', 3}, {'B', 5}}}, {'A', {{'D', 3}, {'B', 4}, {'S', 3}}},
        {'B', {{'A', 4}, {'C', 4}, {'S', 5}}}, {'C', {{'E', 6}, {'B', 6}}},
        {'D', {{'A', 3}, {'G', 5}}}, {'E', {{'C', 6}}}, {'G', {{'D', 5}}}
    };
    unordered_map<char, int> heuristic = {
        {'S', 10}, {'A', 7}, {'B', 6}, {'C', 7},
        {'D', 5}, {'E', 6}, {'G', 0}
    };
    vector<char> route = {'S'};
    int oracle = bmsRecursive(graph, 'S', 'G', route, 0);
    if (oracle == INT_MAX) {
        cout << "Goal not reachable." << endl;
        return -1;
    }
    cout << "Smallest path distance (oracle): " << oracle << endl;
    cout << "\n--- Branch and Bound with Heuristic ---\n";
    int res = branchBoundHeuristic(graph, heuristic, 'S', 'G', oracle);
    if (res == -1) cout << "Goal not reachable.\n";
    else cout << "Best path cost via Branch and Bound + Heuristic: " << res << endl;
}
