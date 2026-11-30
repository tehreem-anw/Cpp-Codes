// FAST-NUCES Campus Wi-Fi Router Hops:
// The FAST Karachi campus has $V$ Wi-Fi routers labeled 0 to V-1. Bidirectional fiber links connect pairs of routers, and every link 
// takes 1 millisecond per hop. Given a starting router src and a destination router dest, find the minimum number of hops required for a 
// data packet to travel from src to dest. If the destination is unreachable, print -1.
#include <iostream>
using namespace std;

const int V = 6;
int adj[V][V];

void addEdge(int u, int v) {
    adj[u][v] = 1;
    adj[v][u] = 1; // Undirected link
}
int shortestHopsWithPath(int src, int dest) {
    int dist[V], parent[V];
    for (int i = 0; i < V; i++) {
        dist[i] = -1;
        parent[i] = -1;
    }

    int queue[V], front = 0, rear = 0;
    dist[src] = 0;
    queue[rear++] = src;

    while (front < rear) {
        int u = queue[front++];
        if (u == dest) break;

        for (int v = 0; v < V; v++) {
            if (adj[u][v] == 1 && dist[v] == -1) {
                dist[v] = dist[u] + 1;
                parent[v] = u;          // Record that we reached v from u
                queue[rear++] = v;
            }
        }
    }

    if (dist[dest] == -1) return -1;

    // Backtrack from dest to src using parent[]
    int path[V], len = 0;
    for (int curr = dest; curr != -1; curr = parent[curr]) {
        path[len++] = curr;
    }

    // Print in reverse (src -> dest)
    cout << "Path: ";
    for (int i = len - 1; i >= 0; i--) {
        cout << path[i] << (i > 0 ? " -> " : "");
    }
    cout << endl;

    return dist[dest];
}
