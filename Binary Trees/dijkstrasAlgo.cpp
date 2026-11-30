#include<iostream>
#include<climits>
using namespace std;

const int MAXN = 100;
int INF = INT_MAX;

int graph[MAXN][MAXN];
int dist[MAXN];
bool visited[MAXN];

int getMinIndex(int n){
    int minDist = INF;
    int minIndex = -1;
    for(int i = 0; i < n; i++){
        if(!visited[i] && dist[i] < minDist){
            minDist = dist[i];
            minIndex = i;
        }
    }
    return minIndex;
}

void dijkstras(int n, int start){
    for(int i = 0; i < n; i++){
        dist[i] = INF;
        visited[i] = false;
    }
    dist[start] = 0;

    for(int count = 0; count < n - 1; count++){
        int u = getMinIndex(n);
        if(u == -1) break;

        visited[u] = true;
        for(int v = 0; v < n; v++){
            if(!visited[v] && graph[u][v] != 0 && dist[u] + graph[u][v] < dist[v]){
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }
}

int main() {
    int n = 5; // Number of vertices (0 to 4)
    
    // Initialize matrix with 0 (no edge)
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            graph[i][j] = 0;

    // Add edges: graph[u][v] = weight
    graph[0][1] = 10;
    graph[0][4] = 5;
    graph[1][2] = 1;
    graph[4][1] = 3;
    graph[4][2] = 9;
    graph[4][3] = 2;
    graph[3][2] = 4;

    dijkstras(n, 0);

    for (int i = 0; i < n; i++) {
        cout << "Distance to " << i << ": " << dist[i] << "\n";
    }
    return 0;
}
