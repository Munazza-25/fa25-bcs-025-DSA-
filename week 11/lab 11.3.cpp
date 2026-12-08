#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph {
private:
    vector<vector<int>> adjacencyList;

    void recursiveDFSHelper(int vertex, vector<bool>& visited) const {
        visited[vertex] = true;
        cout << vertex << " ";

        for (int neighbor : adjacencyList[vertex]) {
            if (!visited[neighbor]) {
                recursiveDFSHelper(neighbor, visited);
            }
        }
    }

public:
    explicit Graph(int numberOfVertices)
        : adjacencyList(numberOfVertices) {}

    int numberOfVertices() const {
        return static_cast<int>(adjacencyList.size());
    }

    void addEdge(int from, int to) {
        if (from < 0 || from >= numberOfVertices() ||
            to < 0 || to >= numberOfVertices()) {
            cout << "Invalid vertex number; edge not added.\n";
            return;
        }

        adjacencyList[from].push_back(to);
        adjacencyList[to].push_back(from);
    }

    void display() const {
        for (int vertex = 0; vertex < numberOfVertices(); vertex++) {
            cout << vertex << ": ";
            for (int neighbor : adjacencyList[vertex]) {
                cout << neighbor << " ";
            }
            cout << '\n';
        }
    }

    void DFS(int start) const {
        if (start < 0 || start >= numberOfVertices()) {
            cout << "Invalid starting vertex.\n";
            return;
        }

        vector<bool> visited(numberOfVertices(), false);
        cout << "DFS: ";
        recursiveDFSHelper(start, visited);
        cout << '\n';
    }

    void BFS(int start) const {
        if (start < 0 || start >= numberOfVertices()) {
            cout << "Invalid starting vertex.\n";
            return;
        }

        vector<bool> visited(numberOfVertices(), false);
        queue<int> pending;

        visited[start] = true;
        pending.push(start);

        cout << "BFS: ";
        while (!pending.empty()) {
            int vertex = pending.front();
            pending.pop();

            cout << vertex << " ";

            for (int neighbor : adjacencyList[vertex]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    pending.push(neighbor);
                }
            }
        }
        cout << '\n';
    }
};

int main() {
    int vertices, edges;

    cout << "Enter number of vertices and edges: ";
    cin >> vertices >> edges;

    if (vertices <= 0 || edges < 0) {
        cout << "Invalid graph size.\n";
        return 1;
    }

    Graph graph(vertices);

    cout << "Enter each edge as two vertex numbers:\n";
    for (int i = 0; i < edges; i++) {
        int from, to;
        cin >> from >> to;
        graph.addEdge(from, to);
    }

    int choice;
    do {
        cout << "\n1. Display graph\n"
             << "2. Run recursive DFS\n"
             << "3. Run BFS\n"
             << "0. Exit\n"
             << "Choose an option: ";
        cin >> choice;

        if (choice == 1) {
            graph.display();
        } else if (choice == 2 || choice == 3) {
            int start;
            cout << "Enter starting vertex: ";
            cin >> start;

            if (choice == 2) {
                graph.DFS(start);
            } else {
                graph.BFS(start);
            }
        } else if (choice != 0) {
            cout << "Invalid option.\n";
        }
    } while (choice != 0);

    return 0;
}
