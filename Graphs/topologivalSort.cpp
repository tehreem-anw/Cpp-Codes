#include<iostream>
using namespace std;

const int V = 6;
int adj[V][V];
int inDegree[V];

void addEdge(int u, int v){
    adj[u][v] = 1;
}

void topologicalSort(){
    for(int u = 0; u < V; u++){
        for(int v = 0; v < V; v++){
            if(adj[u][v] == 1){
                inDegree[v]++;
            }
        }
    }
    int q[V], front = 0, rear = 0;
    for(int u = 0; u < V; u++){
        if(inDegree[u] == 0){
            q[rear++] = u;
        }
    }
    int count = 0;
    while(front < rear){
        int u = q[front++];
        cout << u << " ";
        count++;
        for(int v = 0; v < V; v++){
            if(adj[u][v] == 1){
                inDegree[v]--;
                if(inDegree[v] == 0){
                    q[rear++] = v;
                }
            }
        }
    }
    cout << endl;
    if(count != V){
        cout << "Graph contains a cycle, no topological order." << endl;
    }
}
int main() {
    addEdge(5, 2);
    addEdge(5, 0);
    addEdge(4, 0);
    addEdge(4, 1);
    addEdge(2, 3);
    addEdge(3, 1);
    cout << "Topological Order: ";
    topologicalSort();
    return 0;
}
