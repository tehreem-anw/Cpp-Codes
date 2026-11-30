//Problem Statement: Microservice Dependency Deadlock DetectorA cloud backend at FAST-NUCES consists of $V$ microservices labeled $0$ to 
// $V-1$. During startup, certain services must wait for other services to initialize first. 
// A directed dependency u -> v indicates that Service u depends on Service v.If a circular dependency chain exists 
// (e.g., Service 0 waits for 1, 1 waits for 2, and 2 waits for 0), the system enters a permanent deadlock and fails to boot.
// Task:Write a C++ program using an Adjacency Matrix and Depth-First Search (DFS) (without using STL containers like <vector> or <stack>) 
// to determine whether the microservice architecture can boot safely or if a deadlock exists.Input: Number of services $V$, number of 
// dependencies $E$, followed by $E$ directed pairs (u, v).Output: Print "System Boot Successful: No Circular Dependency" if the graph 
// is a DAG, or "Critical Error: Circular Deadlock Detected" if a cycle exists.
