#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w; // u = start vertex, v = end vertex, w = weight
};

void printPath(vector<int>& parent, int v) {
    if (parent[v] == -1) {
        cout << v;
        return;
    }
    printPath(parent, parent[v]);
    cout << " -> " << v;
}

void bellmanFord(int V, int E, vector<Edge>& edges, int src) {
    vector<int> dist(V, INT_MAX);
    vector<int> parent(V, -1); // To store shortest path tree
    dist[src] = 0;

    // Relax edges |V|-1 times
    for (int i = 1; i <= V - 1; i++) {
        for (int j = 0; j < E; j++) {
            int u = edges[j].u;
            int v = edges[j].v;
            int w = edges[j].w;
            if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u; // store parent for path reconstruction
            }
        }
    }

    // Check for negative-weight cycles
    for (int j = 0; j < E; j++) {
        int u = edges[j].u;
        int v = edges[j].v;
        int w = edges[j].w;
        if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
            cout << "Graph contains a negative weight cycle\n";
            return;
        }
    }

    // Print shortest distances and paths
    cout << "Shortest paths from Source " << src << ":\n";
    for (int i = 0; i < V; i++) {
        cout << "Vertex " << i << " \t Distance = ";
        if (dist[i] == INT_MAX) {
            cout << "INF \t Path = Not reachable\n";
        } else {
            cout << dist[i] << " \t Path = ";
            printPath(parent, i);
            cout << "\n";
        }
    }
}

int main() {
    int V, E;
    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    vector<Edge> edges(E);

    cout << "Enter edges (u v w):\n";
    cout << "   u = start vertex, v = end vertex, w = weight (+/- allowed)\n";
    for (int i = 0; i < E; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    int src;
    cout << "Enter source vertex: ";
    cin >> src;

    clock_t start = clock();
    bellmanFord(V, E, edges, src);
    clock_t end = clock();

    double time_taken = double(end - start) / CLOCKS_PER_SEC;
    cout << "Time taken: " << fixed << setprecision(6) << time_taken << " sec\n";
    cout << "Expected Time Complexity: O(V * E)\n";

    return 0;
}
