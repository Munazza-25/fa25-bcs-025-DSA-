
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

// BFS using Queue
void BFS(int start)
{
    int queue[MAX];

    int front = 0;
    int rear = -1;

    // Mark starting vertex as visited
    visited[start] = true;

    // Insert starting vertex into queue
    queue[++rear] = start;

    // Continue until queue becomes empty
    while (front <= rear)
    {
        // Remove vertex from front
        int current = queue[front++];

        // Display current vertex
        cout << vertices[current] << " ";

        // Check all adjacent vertices
        for (int i = 0; i < vertexCount; i++)
        {
            if (adj[current][i] == 1 && visited[i] == false)
            {
                // Mark vertex as visited
                visited[i] = true;

                // Insert vertex into queue
                queue[++rear] = i;
            }
        }
    }
}

int main()
{
    // Initialize graph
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

    cout << "BFS Traversal: ";

    // Start BFS from S
    BFS(0);

    return 0;
}

