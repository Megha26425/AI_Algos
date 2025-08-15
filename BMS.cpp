
#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <algorithm>
using namespace std;

void britishMuseumSearch(unordered_map<char, vector<char>> &graph, char start, char goal) {
    
    queue<pair<char, vector<char>>> q;
    q.push({start, {start}}); // Start path is just the starting node

    cout << "Starting British Museum Search from " << start << " to " << goal << "\n\n";

    while (!q.empty()) {
        auto [current, path] = q.front();
        q.pop();


        cout << "Currently at node " << current << " | Path taken: ";
        for (char c : path) cout << c << " ";
        cout << "\n";


        if (current == goal) {
            cout << "Found goal....... ze path: ";
            for (char c : path) cout << c << " ";
            cout << "\n\n";
            continue;
        }

        vector<char> neighbors = graph[current];
        sort(neighbors.begin(), neighbors.end());

        for (char n : neighbors) {
            if (find(path.begin(), path.end(), n) == path.end()) {
                vector<char> new_path = path; 
                new_path.push_back(n);        
                q.push({n, new_path});        
            }
        }
    }
}

int main() {
    // A simple graph in adjacency list form
    unordered_map<char, vector<char>> graph;
    graph['S'] = {'A', 'B'};
    graph['A'] = {'D', 'B', 'S'};
    graph['B'] = {'A', 'C', 'S'};
    graph['C'] = {'E', 'B'};
    graph['D'] = {'A', 'G'};
    graph['E'] = {'C'};
    graph['G'] = {'D'};

    britishMuseumSearch(graph, 'S', 'G');
}
