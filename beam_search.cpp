#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <algorithm>
using namespace std;

bool beamSearch(unordered_map<char, vector<pair<char, int>>> &graph,
                unordered_map<char, int> &heuristic,
                char start, char goal, size_t width)
{
    auto cmp = [&](const pair<char, vector<char>> &a, const pair<char, vector<char>> &b) {
        return heuristic[a.first] > heuristic[b.first];
    };
    priority_queue<pair<char, vector<char>>, vector<pair<char, vector<char>>>, decltype(cmp)> curr(cmp);
    curr.push({start, {start}});

    while (!curr.empty()) {
        priority_queue<pair<char, vector<char>>, vector<pair<char, vector<char>>>, decltype(cmp)> nxt(cmp);

        while (!curr.empty()) {
            auto [node, path] = curr.top();
            curr.pop();
            if (node == goal) {
                cout << "Path found: ";
                for (char c : path) cout << c << " ";
                cout << endl;
                return true;
            }
            for (auto &nb : graph[node]) {
                auto newPath = path;
                newPath.push_back(nb.first);
                nxt.push({nb.first, newPath});
            }
        }
        vector<pair<char, vector<char>>> keep;
        while (!nxt.empty() && keep.size() < width) {
            keep.push_back(nxt.top());
            nxt.pop();
        }
        for (auto &p : keep) curr.push(p);
    }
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
    if (!beamSearch(graph, heuristic, 'S', 'G', 2))
        cout << "Goal not reachable." << endl;
}
