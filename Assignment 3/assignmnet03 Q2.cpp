
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

// Structure to store vehicle information
struct Vehicle {
    int id;
    int fuel;
    int time;
    int passengers;
};

// Comparator for highest fuel priority
struct FuelPriority {

    bool operator()(Vehicle a, Vehicle b) {

        // Smaller ID gets priority if fuel is equal
        if (a.fuel == b.fuel)
            return a.id > b.id;

        // Higher fuel gets higher priority
        return a.fuel < b.fuel;
    }
};

// Comparator for earliest arrival time
struct TimePriority {

    bool operator()(Vehicle a, Vehicle b) {

        // Smaller ID gets priority if time is equal
        if (a.time == b.time)
            return a.id > b.id;

        // Lower arrival time gets higher priority
        return a.time > b.time;
    }
};

// Comparator for highest passenger count
struct PassengerPriority {

    bool operator()(Vehicle a, Vehicle b) {

        // Smaller ID gets priority if passenger count is equal
        if (a.passengers == b.passengers)
            return a.id > b.id;

        // Higher passenger count gets higher priority
        return a.passengers < b.passengers;
    }
};

int main() {

    // Create fuel-wise priority queue
    priority_queue<
        Vehicle,
        vector<Vehicle>,
        FuelPriority
    > fuelQueue;

    // Create time-wise priority queue
    priority_queue<
        Vehicle,
        vector<Vehicle>,
        TimePriority
    > timeQueue;

    // Create passenger-wise priority queue
    priority_queue<
        Vehicle,
        vector<Vehicle>,
        PassengerPriority
    > passengerQueue;

    // Given fuel values
    int fuelData[10] = {
        37, 105, 41, 87, 313,
        76, 225, 198, 76, 115
    };

    // Input information for 10 vehicles
    for (int i = 0; i < 10; i++) {

        Vehicle v;

        // Assign vehicle ID
        v.id = i + 1;

        // Assign given fuel value
        v.fuel = fuelData[i];

        cout << "\nVehicle " << v.id << endl;

        cout << "Fuel: " << v.fuel << " litres\n";

        // Input arrival time
        cout << "Enter arrival time: ";
        cin >> v.time;

        // Input passenger count
        cout << "Enter passenger count: ";
        cin >> v.passengers;

        // Insert vehicle into all three queues
        fuelQueue.push(v);
        timeQueue.push(v);
        passengerQueue.push(v);
    }

    // Display fuel-wise priority
    cout << "\n--- Fuel-wise Priority ---\n";

    while (!fuelQueue.empty()) {

        Vehicle v = fuelQueue.top();

        cout << "Vehicle " << v.id
             << " | Fuel: " << v.fuel
             << " litres\n";

        fuelQueue.pop();
    }

    // Display time-wise priority
    cout << "\n--- Time-wise Priority ---\n";

    while (!timeQueue.empty()) {

        Vehicle v = timeQueue.top();

        cout << "Vehicle " << v.id
             << " | Arrival Time: " << v.time
             << endl;

        timeQueue.pop();
    }

    // Display passenger-wise priority
    cout << "\n--- Passenger-wise Priority ---\n";

    while (!passengerQueue.empty()) {

        Vehicle v = passengerQueue.top();

        cout << "Vehicle " << v.id
             << " | Passengers: " << v.passengers
             << endl;

        passengerQueue.pop();
    }

    return 0;
}

