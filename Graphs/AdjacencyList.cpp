#include<iostream>
using namespace std;

struct Node{
    int vertex;
    Node* next;
};

const int V = 5;
Node* head[V];

void init(){
    for(int i = 0; i < V; i++){
        head[i] = NULL;
    }
}

void addNeighbor(int u, int v){
    Node* newNode = new Node;
    newNode->vertex = v;
    newNode->next = head[u];
    head[u] = newNode;
}

void addEdge(int u, int v){
    addNeighbor(u, v);
    addNeighbor(v, u);
}

void printGraph(){
    for(int u = 0; u < V; u++){
        cout << "Vertex " << u << " neighbors: ";
        Node* curr = head[u];
        while(curr != NULL){
            cout << curr->vertex << "->";
            curr = curr->next;
        }
    }
    cout << "NULL" << endl;
}

int main() {
    init();

    addEdge(0, 1);
    addEdge(0, 4);
    addEdge(1, 2);
    addEdge(1, 3);
    addEdge(3, 4);

    printGraph();
    return 0;
}
