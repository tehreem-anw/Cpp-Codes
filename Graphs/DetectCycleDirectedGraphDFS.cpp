//Problem Statement: Microservice Dependency Deadlock DetectorA cloud backend at FAST-NUCES consists of $V$ microservices labeled $0$ to 
// $V-1$. During startup, certain services must wait for other services to initialize first. 
// A directed dependency u -> v indicates that Service u depends on Service v.If a circular dependency chain exists 
// (e.g., Service 0 waits for 1, 1 waits for 2, and 2 waits for 0), the system enters a permanent deadlock and fails to boot.
// Task:Write a C++ program using an Adjacency Matrix and Depth-First Search (DFS) (without using STL containers like <vector> or <stack>) 
// to determine whether the microservice architecture can boot safely or if a deadlock exists.Input: Number of services $V$, number of 
// dependencies $E$, followed by $E$ directed pairs (u, v).Output: Print "System Boot Successful: No Circular Dependency" if the graph 
// is a DAG, or "Critical Error: Circular Deadlock Detected" if a cycle exists.

#include<iostream>
using namespace std;

const int V = 4;
int adj[V][V];
bool visited[V];                // Detect cycle in directed graph using DFS
bool recStack[V];

void addEdge(int u, int v){
    adj[u][v] = 1;
}

bool hasCycle(int u){
    visited[u] = true;
    recStack[u] = true;
    for(int v = 0; v < V; v++){
        if(adj[u][v] == 1){
            if(!visited[v] && hasCycle(v)){
                return true;
            }
            else if(recStack[v]){
                return true;
            }
        }
    }
    recStack[u] = false;
    return false;
}

int main() {
    addEdge(0, 1);
    addEdge(1, 2);
    addEdge(2, 0); // Cycle: 0 -> 1 -> 2 -> 0
    addEdge(2, 3);

    bool cycle = false;
    for (int i = 0; i < V; i++) {
        if (!visited[i] && hasCycle(i)) {
            cycle = true;
            break;
        }
    }

    if (cycle) cout << "Deadlock (Cycle) Detected!" << endl;
    else cout << "No Cycle" << endl;
    return 0;
}
