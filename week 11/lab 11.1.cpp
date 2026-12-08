#include <iostream>
#include <vector>
using namespace std;

void recursiveDFS(int vertex,
                  const vector<vector<int>>& graph,
                  vector<bool>& visited) {
    visited[vertex] = true;
    cout << vertex << " ";

    for (int neighbor : graph[vertex]) {
        if (!visited[neighbor]) {
            recursiveDFS(neighbor, graph, visited);
        }
    }
}

int main() {
    int vertices, edges;
    cout << "Enter number of vertices and edges: ";
    cin >> vertices >> edges;

    vector<vector<int>> graph(vertices);

    cout << "Enter each edge as two vertex numbers:\n";
    for (int i = 0; i < edges; i++) {
        int from, to;
        cin >> from >> to;

        if (from < 0 || from >= vertices || to < 0 || to >= vertices) {
            cout << "Invalid vertex number.\n";
            return 1;
        }

        graph[from].push_back(to);
        graph[to].push_back(from); // Remove this line for a directed graph.
    }

    int start;
    cout << "Enter starting vertex: ";
    cin >> start;

    if (start < 0 || start >= vertices) {
        cout << "Invalid starting vertex.\n";
        return 1;
    }

    vector<bool> visited(vertices, false);
    cout << "Recursive DFS: ";
    recursiveDFS(start, graph, visited);
    cout << '\n';

    return 0;
}
