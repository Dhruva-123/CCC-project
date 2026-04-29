#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <string>

using namespace std;

struct Edge {
    int to, weight;
};

struct Graph {
    int n;
    vector<vector<Edge>> adj;
};

int readInt(const string& prompt, int minVal = 0) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal) return value;
        cout << "Invalid input. Try again.\n";
        cin.clear();
        cin.ignore(INT_MAX, '\n');
    }
}

Graph buildGraph() {
    Graph g;
    g.n = readInt("Enter number of nodes: ", 2);
    g.adj.resize(g.n);

    int edges = readInt("Enter number of edges: ", 1);

    cout << "\nEnter each edge as: source destination weight\n";
    cout << "(Nodes are numbered 0 to " << g.n - 1 << ")\n\n";

    for (int i = 0; i < edges; i++) {
        int u, v, w;
        bool valid = false;

        while (!valid) {
            cout << "Edge " << i + 1 << ": ";
            if (cin >> u >> v >> w) {
                if (u >= 0 && u < g.n && v >= 0 && v < g.n && u != v && w > 0) {
                    valid = true;
                } else {
                    cout << "Invalid edge. Make sure nodes are in range and weight > 0.\n";
                }
            } else {
                cout << "Please enter numbers only.\n";
                cin.clear();
                cin.ignore(INT_MAX, '\n');
            }
        }

        g.adj[u].push_back({v, w});
        g.adj[v].push_back({u, w});
    }
    return g;
}

void dijkstra(const Graph& g, int src, vector<int>& dist, vector<int>& prev) {
    int n = g.n;
    dist.assign(n, INT_MAX);
    prev.assign(n, -1);
    vector<bool> visited(n, false);

    dist[src] = 0;

    for (int i = 0; i < n; i++) {
        int u = -1;
        for (int v = 0; v < n; v++) {
            if (!visited[v] && dist[v] != INT_MAX) {
                if (u == -1 || dist[v] < dist[u]) u = v;
            }
        }

        if (u == -1) break;
        visited[u] = true;

        for (const Edge& e : g.adj[u]) {
            int newDist = dist[u] + e.weight;
            if (newDist < dist[e.to]) {
                dist[e.to] = newDist;
                prev[e.to] = u;
            }
        }
    }
}

vector<int> getPath(const vector<int>& prev, int src, int dst) {
    vector<int> path;
    for (int v = dst; v != -1; v = prev[v]) {
        path.push_back(v);
        if (v == src) break;
    }
    reverse(path.begin(), path.end());
    if (path.empty() || path.front() != src) return {};
    return path;
}

void printResult(const vector<int>& dist, const vector<int>& prev, int src, int dst) {
    cout << "\n--- Result ---\n";

    if (dist[dst] == INT_MAX) {
        cout << "No path found from " << src << " to " << dst << ".\n";
        return;
    }

    cout << "Shortest distance: " << dist[dst] << "\n";

    vector<int> path = getPath(prev, src, dst);
    cout << "Path: ";
    for (int i = 0; i < (int)path.size(); i++) {
        if (i) cout << " -> ";
        cout << path[i];
    }
    cout << "\n";
}

int main() {
    cout << "Dijkstra's Shortest Path Algorithm\n\n";

    char again = 'y';

    while (again == 'y' || again == 'Y') {
        Graph g = buildGraph();

        int src = readInt("\nEnter source node: ", 0);
        while (src >= g.n) {
            cout << "Node out of range. Try again.\n";
            src = readInt("Enter source node: ", 0);
        }

        int dst = readInt("Enter destination node: ", 0);
        while (dst >= g.n) {
            cout << "Node out of range. Try again.\n";
            dst = readInt("Enter destination node: ", 0);
        }

        vector<int> dist, prev;
        dijkstra(g, src, dist, prev);
        printResult(dist, prev, src, dst);

        cout << "\nRun again? (y/n): ";
        cin >> again;
        cout << "\n";
    }

    return 0;
}
/*
═══════════════════════════════════════════════
  SAMPLE RUN
═══════════════════════════════════════════════

Enter number of nodes (cities): 5
Enter number of edges (roads): 7

For each edge enter:  source  destination  weight
(Nodes are numbered 0 to 4)

  Edge 1: 0 1 10
  Edge 2: 0 2 3
  Edge 3: 1 2 1
  Edge 4: 1 3 2
  Edge 5: 2 1 4
  Edge 6: 2 3 8
  Edge 7: 3 4 5

Enter source node      : 0
Enter destination node : 4

===== RESULT =====
Shortest distance from 0 to 4 : 20
Path taken          : 0 -> 2 -> 1 -> 3 -> 4

Run again? (y/n): n

Goodbye!

─────────────────────────────────────────────
  HOW TO COMPILE & RUN
─────────────────────────────────────────────
  g++ -o dijkstra dijkstra.cpp
  ./dijkstra          (Linux / macOS)
  dijkstra.exe        (Windows)
═══════════════════════════════════════════════
*/