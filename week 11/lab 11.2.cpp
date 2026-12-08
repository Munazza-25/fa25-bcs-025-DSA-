#include <iostream>
#include <vector>
#include <queue>
using namespace std;

void BFS(int start, const vector<vector<int>>& graph) {
    vector<bool> visited(graph.size(), false);
    queue<int> pending;

    visited[start] = true;
    pending.push(start);

    while (!pending.empty()) {
        int vertex = pending.front();
        pending.pop();

        cout << vertex << " ";

        for (int neighbor : graph[vertex]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                pending.push(neighbor);
            }
        }
    }

    cout << '\n';
}

int main() {
    int vertices, edges;
    cout << "Enter number of vertices and edges: ";
    cin >> vertices >> edges;

    if (vertices <= 0 || edges < 0) {
        cout << "Invalid graph size.\n";
        return 1;
    }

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

    cout << "BFS: ";
    BFS(start, graph);

    return 0;
}
