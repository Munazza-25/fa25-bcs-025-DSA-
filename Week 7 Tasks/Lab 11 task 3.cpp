
#include <iostream>
using namespace std;

#define MAX 10

int adj[MAX][MAX];
bool visited[MAX];
string events[MAX];
int eventCount = 0;

// Add event as a vertex
void addEvent(string name)
{
    if (eventCount < MAX)
    {
        events[eventCount] = name;
        eventCount++;

        cout << "Event added successfully!\n";
    }
    else
    {
        cout << "Event list is full!\n";
    }
}

// Connect two events
void connectEvents(int start, int end)
{
    if (start >= 0 && start < eventCount &&
        end >= 0 && end < eventCount)
    {
        adj[start][end] = 1;
        adj[end][start] = 1;

        cout << "Events connected successfully!\n";
    }
    else
    {
        cout << "Invalid event number!\n";
    }
}

// Display all events and their connections
void displayGraph()
{
    cout << "\nEvent Connections:\n";

    for (int i = 0; i < eventCount; i++)
    {
        cout << events[i] << " --> ";

        for (int j = 0; j < eventCount; j++)
        {
            if (adj[i][j] == 1)
            {
                cout << events[j] << " ";
            }
        }

        cout << endl;
    }
}

// Recursive DFS for event connections
void DFS(int vertex)
{
    visited[vertex] = true;

    cout << events[vertex] << " ";

    for (int i = 0; i < eventCount; i++)
    {
        if (adj[vertex][i] == 1 && !visited[i])
        {
            DFS(i);
        }
    }
}

int main()
{
    int choice;
    int start, end;

    // Initialize adjacency matrix
    for (int i = 0; i < MAX; i++)
    {
        visited[i] = false;

        for (int j = 0; j < MAX; j++)
        {
            adj[i][j] = 0;
        }
    }

    do
    {
        cout << "\n===== EVENT PLANNER GRAPH =====\n";
        cout << "1. Add Event\n";
        cout << "2. Connect Events\n";
        cout << "3. Display Graph\n";
        cout << "4. DFS Traversal\n";
        cout << "5. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
            {
                string name;

                cout << "Enter event name: ";
                cin >> name;

                addEvent(name);
                break;
            }

            case 2:
            {
                cout << "Enter first event number (0 to "
                     << eventCount - 1 << "): ";
                cin >> start;

                cout << "Enter second event number (0 to "
                     << eventCount - 1 << "): ";
                cin >> end;

                connectEvents(start, end);
                break;
            }

            case 3:
            {
                displayGraph();
                break;
            }

            case 4:
            {
                if (eventCount == 0)
                {
                    cout << "No events available!\n";
                    break;
                }

                // Reset visited array
                for (int i = 0; i < MAX; i++)
                {
                    visited[i] = false;
                }

                cout << "DFS Traversal: ";
                DFS(0);

                cout << endl;
                break;
            }

            case 5:
            {
                cout << "Program ended!";
                break;
            }

            default:
            {
                cout << "Invalid choice!";
            }
        }

    } while (choice != 5);

    return 0;
}

