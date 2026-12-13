#include <iostream>
using namespace std;

const int V = 5;
const int INF = 999999;
int graph[V][V];

void addEdge(int u, int v, int w) {
    graph[u][v] = w;
    // graph[v][u] = w; // Uncomment this line if the graph is undirected!
}

void printPath(int parent[], int j) {
    if (parent[j] == -1) {
        cout << j;
        return;
    }
    printPath(parent, parent[j]);
    cout << " -> " << j;
}

void dijkstra(int src) {
    int dist[V];
    int parent[V];
    bool visited[V];

    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;
        visited[i] = false;
    }
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        // 1. Pick the unvisited vertex with the minimum distance
        int u = -1;
        for (int v = 0; v < V; v++) {
            if (!visited[v] && (u == -1 || dist[v] < dist[u])) {
                u = v;
            }
        }

        if (u == -1 || dist[u] == INF) break; // Remaining nodes are unreachable
        visited[u] = true;

        // 2. Relax all neighbors of u
        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] != 0 && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    // Print results
    cout << "Vertex\tDistance\tPath\n";
    for (int i = 0; i < V; i++) {
        cout << src << " -> " << i << "\t" << dist[i] << "\t\t";
        printPath(parent, i);
        cout << endl;
    }
}

int main() {
    addEdge(0, 1, 10);
    addEdge(0, 4, 5);
    addEdge(1, 2, 1);
    addEdge(4, 1, 3);
    addEdge(4, 2, 9);
    addEdge(4, 3, 2);
    addEdge(3, 2, 4);

    dijkstra(0);
    return 0;
}
