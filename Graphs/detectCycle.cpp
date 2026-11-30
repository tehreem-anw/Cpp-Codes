#include<iostream>
using namespace std;

const int V = 6;
int adj[V][V];
bool visited[V];
int queue[V];
int front = 0, rear = 0;

void addEdge(int u, int v){
    adj[u][v] = 1;
    adj[v][u] = 1;
}

bool hasCycle(int u, int parent){
    visited[u] = true;
    for(int v = 0; v < V; v++){
        if(adj[u][v] == 1){
            if(!visited[v]){
                if(hasCycle(v, u)){
                    return true;
                }
            }
            else if(v != parent){
                return true;
            }
        }
    }
    return false;
}

int main() {
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 3);
    addEdge(1, 4);
    addEdge(2, 4);
    addEdge(3, 5);
    addEdge(4, 5);
    if(hasCycle(0, -1)){
        cout << "Graph has a cycle." << endl;
    }
    else{
        cout << "Graph does not have a cycle." << endl;
    }
    return 0;
}
