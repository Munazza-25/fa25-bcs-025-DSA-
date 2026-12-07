
#include <iostream>
using namespace std;

#define MAX 10

int adj[MAX][MAX];
bool visited[MAX];
char vertices[MAX];
int vertexCount = 0;

// Add vertex to graph
void addVertex(char label)
{
    vertices[vertexCount] = label;
    vertexCount++;
}

// Add edge between two vertices
void addEdge(int start, int end)
{
    adj[start][end] = 1;
    adj[end][start] = 1;
}

// Recursive DFS function
void DFS(int vertex)
{
    // Mark current vertex as visited
    visited[vertex] = true;

    // Display current vertex
    cout << vertices[vertex] << " ";

    // Check all adjacent vertices
    for (int i = 0; i < vertexCount; i++)
    {
        // Visit only unvisited adjacent vertices
        if (adj[vertex][i] == 1 && visited[i] == false)
        {
            DFS(i);
        }
    }
}

int main()
{
    // Initialize adjacency matrix and visited array
    for (int i = 0; i < MAX; i++)
    {
        visited[i] = false;

        for (int j = 0; j < MAX; j++)
        {
            adj[i][j] = 0;
        }
    }

    // Add vertices
    addVertex('S');
    addVertex('A');
    addVertex('B');
    addVertex('C');
    addVertex('D');

    // Add edges
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(0, 3);
    addEdge(1, 4);
    addEdge(2, 4);
    addEdge(3, 4);

    cout << "Recursive DFS Traversal: ";

    // Start DFS from vertex S
    DFS(0);

    return 0;
}

