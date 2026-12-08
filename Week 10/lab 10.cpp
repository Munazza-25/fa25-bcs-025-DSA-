
#include <iostream>
#include <string>
using namespace std;

// Structure to store patient information
struct Patient {
    int id;
    string name;
    int age;
    string condition;
    int priority;

    Patient(int i, string n, int a, string c, int p) {
        id = i;
        name = n;
        age = a;
        condition = c;
        priority = p;
    }
};

// Node structure for priority queue
struct Node {
    Patient patient;
    Node* next;

    Node(Patient p) : patient(p) {
        next = nullptr;
    }
};

// Priority Queue class
class HospitalQueue {
private:
    Node* front;

public:
    HospitalQueue() {
        front = nullptr;
    }

    // Register patient according to priority
    void registerPatient(Patient p) {
        Node* newNode = new Node(p);

        // If queue is empty or new patient has higher priority
        if (front == nullptr ||
            p.priority < front->patient.priority) {

            newNode->next = front;
            front = newNode;
        }
        else {
            Node* temp = front;

            // Find correct position
            while (temp->next != nullptr &&
                   temp->next->patient.priority <= p.priority) {
                temp = temp->next;
            }

            newNode->next = temp->next;
            temp->next = newNode;
        }

        cout << "Patient registered successfully!\n";
    }

    // Display all registered patients
    void displayPatients() {
        if (front == nullptr) {
            cout << "No patients registered.\n";
            return;
        }

        Node* temp = front;

        cout << "\n--- Hospital Patient Queue ---\n";

        while (temp != nullptr) {
            cout << "ID: " << temp->patient.id << endl;
            cout << "Name: " << temp->patient.name << endl;
            cout << "Age: " << temp->patient.age << endl;
            cout << "Condition: " << temp->patient.condition << endl;
            cout << "Priority: " << temp->patient.priority << endl;
            cout << "--------------------------\n";

            temp = temp->next;
        }
    }

    // Treat patient with highest priority
    void treatPatient() {
        if (front == nullptr) {
            cout << "No patients waiting for treatment.\n";
            return;
        }

        Node* temp = front;

        cout << "\nTreating Patient:\n";
        cout << "ID: " << temp->patient.id << endl;
        cout << "Name: " << temp->patient.name << endl;
        cout << "Condition: " << temp->patient.condition << endl;

        // Remove patient from queue
        front = front->next;

        delete temp;

        cout << "Patient treatment completed.\n";
    }

    // Check next patient
    void nextPatient() {
        if (front == nullptr) {
            cout << "No patients in queue.\n";
            return;
        }

        cout << "\nNext Patient: "
             << front->patient.name << endl;

        cout << "Condition: "
             << front->patient.condition << endl;

        cout << "Priority: "
             << front->patient.priority << endl;
    }
};

// Main function
int main() {
    HospitalQueue hospital;

    int choice;
    int id, age, priority;
    string name, condition;

    do {
        cout << "\n===== HOSPITAL REGISTRATION SYSTEM =====\n";
        cout << "1. Register Patient\n";
        cout << "2. Display Patients\n";
        cout << "3. Treat Next Patient\n";
        cout << "4. Show Next Patient\n";
        cout << "5. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Enter Patient ID: ";
            cin >> id;

            cout << "Enter Patient Name: ";
            cin >> name;

            cout << "Enter Patient Age: ";
            cin >> age;

            cout << "Enter Condition (Critical/Serious/Normal): ";
            cin >> condition;

            // Assign priority
            if (condition == "Critical" ||
                condition == "critical") {
                priority = 1;
            }
            else if (condition == "Serious" ||
                     condition == "serious") {
                priority = 2;
            }
            else {
                priority = 3;
                condition = "Normal";
            }

            // Create patient and register
            Patient p(id, name, age, condition, priority);

            hospital.registerPatient(p);
            break;

        case 2:
            hospital.displayPatients();
            break;

        case 3:
            hospital.treatPatient();
            break;

        case 4:
            hospital.nextPatient();
            break;

        case 5:
            cout << "Exiting Hospital System.\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}

