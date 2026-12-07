#include <iostream> 
#include <vector> 
#include <queue> 
#include <algorithm> 
#include <climits> 
#include <string> 
using namespace std; 
 
const int V = 8; 
// Store the graph using adjacency list 
vector<pair<int, int> > graph[V]; 
 
// Store vertex names 
string names = "ABCDEFGH"; 
 
// Function to add an undirected weighted edge 
void addEdge(int u, int v, int w) { 
    graph[u].push_back(make_pair(v, w)); 
    graph[v].push_back(make_pair(u, w)); 
} 
 
// Depth First Search (DFS) 
void DFS(int node, bool visited[]) { 
 
    // Mark current vertex as visited 
    visited[node] = true; 
 
    // Display current vertex 
    cout << names[node] << " "; 
 
    // Visit all unvisited adjacent vertices 
    for (int i = 0; i < graph[node].size(); i++) { 
 
        int next = graph[node][i].first; 
 
        if (!visited[next]) { 
            DFS(next, visited); 
        } 
    } 
} 
 
// Breadth First Search (BFS) 
void BFS(int start) { 
 
    // Create visited array and queue 
    bool visited[V] = {false}; 
    queue<int> q; 
 
    // Mark starting vertex as visited 
    visited[start] = true; 
    q.push(start); 
 
    // Process vertices until queue becomes empty 
    while (!q.empty()) { 
 
        // Get and remove front vertex 
        int node = q.front(); 
        q.pop(); 
 
        cout << names[node] << " "; 
 
        // Visit all unvisited adjacent vertices 
        for (int i = 0; i < graph[node].size(); i++) { 
 
            int next = graph[node][i].first; 
 
            if (!visited[next]) { 
                visited[next] = true; 
                q.push(next); 
            } 
        } 
    } 
} 
 
// Dijkstra's Shortest Path Algorithm 
void Dijkstra(int start) { 
 
    // Initialize all distances with infinity 
    vector<int> dist(V, INT_MAX); 
 
    // Create a minimum priority queue 
    priority_queue< 
        pair<int, int>, 
        vector<pair<int, int> >, 
        greater<pair<int, int> > 
    > pq; 
 
    // Set starting vertex distance to zero 
    dist[start] = 0; 
    pq.push(make_pair(0, start)); 
 
    // Process vertices 
    while (!pq.empty()) { 
 
        int d = pq.top().first; 
        int node = pq.top().second; 
        pq.pop(); 
 
        // Skip outdated entries 
        if (d != dist[node]) 
            continue; 
 
        // Check adjacent vertices 
        for (int i = 0; i < graph[node].size(); i++) { 
 
            int next = graph[node][i].first; 
            int weight = graph[node][i].second; 
 
            // Update distance if shorter path is found 
            if (dist[node] + weight < dist[next]) { 
 
                dist[next] = dist[node] + weight; 
                pq.push(make_pair(dist[next], next)); 
            } 
        } 
    } 
 
    // Display shortest distances 
    cout << "\nShortest Distances from A:\n"; 
 
    for (int i = 0; i < V; i++) { 
 
        cout << names[i] << " = "; 
 
        if (dist[i] == INT_MAX) 
            cout << "INF"; 
        else 
            cout << dist[i]; 
 
        cout << endl; 
    } 
} 
 
// Kahn's Algorithm for Topological Sorting 
void Kahn(int n, vector<int> adj[]) { 
 
    // Store indegree of every vertex 
    vector<int> indegree(n, 0); 
 
    // Calculate indegree 
    for (int i = 0; i < n; i++) { 
 
        for (int j = 0; j < adj[i].size(); j++) { 
            indegree[adj[i][j]]++; 
        } 
    } 
 
    // Create queue 
    queue<int> q; 
 
    // Insert vertices with zero indegree 
    for (int i = 0; i < n; i++) { 
 
        if (indegree[i] == 0) 
            q.push(i); 
    } 
    int count = 0; 
    cout << "\nTopological Order: "; 
    // Process vertices 
    while (!q.empty()) { 
        int node = q.front(); 
        q.pop(); 
        cout << names[node] << " "; 
        count++; 
        // Reduce indegree of adjacent vertices 
        for (int j = 0; j < adj[node].size(); j++) { 
 
            int next = adj[node][j]; 
            indegree[next]--; 
 
            if (indegree[next] == 0) 
                q.push(next); 
        } 
    } 
    // Check for cycle 
    if (count != n) 
        cout << "\nCycle detected!"; 
    cout << endl; 
} 
int main() { 
 
    // Add edges of the given weighted graph 
 
    addEdge(0, 1, 1);   // A-B 
    addEdge(0, 2, 2);   // A-C 
    addEdge(0, 3, 3);   // A-D 
    addEdge(1, 3, 5);   // B-D 
    addEdge(1, 7, 12);  // B-H 
    addEdge(2, 3, 2);   // C-D 
    addEdge(2, 4, 4);   // C-E 
    addEdge(3, 4, 1);   // D-E 
    addEdge(3, 5, 1);   // D-F 
    addEdge(4, 6, 6);   // E-G 
    addEdge(6, 7, 2);   // G-H 
 
    // Sort neighbors alphabetically 
    for (int i = 0; i < V; i++) { 
        sort(graph[i].begin(), graph[i].end()); 
    } 
    // Perform DFS starting from A 
    bool visited[V] = {false}; 
    cout << "DFS Traversal: "; 
    DFS(0, visited); 
 
    // Perform BFS starting from A 
    cout << "\n\nBFS Traversal: "; 
    BFS(0); 
 
    // Perform Dijkstra's Algorithm 
    cout << endl; 
    Dijkstra(0); 
 
    // Create separate directed graph for Kahn's Algorithm 
    vector<int> directedGraph[V]; 
    directedGraph[0].push_back(1); 
    directedGraph[0].push_back(2); 
    directedGraph[1].push_back(3); 
    directedGraph[2].push_back(3); 
    directedGraph[3].push_back(4); 
    directedGraph[4].push_back(5); 
    directedGraph[5].push_back(6); 
    directedGraph[6].push_back(7); 
    // Perform Kahn's Algorithm 
    Kahn(V, directedGraph); 
    return 0; 
} 

