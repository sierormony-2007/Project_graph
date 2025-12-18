#include <iostream>
#include <vector>
#include <queue>
using namespace std;

typedef struct {
    int id;
    char status; // 'C' = Cured, 'A' = Affected, 'I' = Infected
} People;

class Graph {
private:
    vector<People> people;           // Store all people
    vector<vector<int>> adj;         // Adjacency list
    vector<int> distanceToNext;      // Distance from person i to person i+1
    const int MAX_DISTANCE = 2;      // Maximum distance for disease spread (2 meters)
    int numVertices;

public:
    Graph(int vertices) {
        numVertices = vertices;
        adj.resize(vertices);
        people.resize(vertices);
        distanceToNext.resize(vertices, 999);
        
        // Initialize all people
        for(int i = 0; i < vertices; i++) {
            people[i].id = i;
            people[i].status = 'C';
        }
    }

    // Add person with their status
    void addPerson(int id, char status) {
        if(id >= 0 && id < numVertices) {
            people[id].id = id;
            people[id].status = status;
        }
    }

    // Set distance from person i to person i+1
    void setDistanceToNext(int person, int distance) {
        if(person >= 0 && person < numVertices - 1) {
            distanceToNext[person] = distance;
            
            // Add edge if within 2 meters
            if(distance <= MAX_DISTANCE) {
                adj[person].push_back(person + 1);
                adj[person + 1].push_back(person);
            }
        }
    }

    // Spread disease based on adjacency (connected neighbors)
    void spreadDisease() {
        vector<char> newStatus = vector<char>(numVertices);
        
        // Copy current status
        for(int i = 0; i < numVertices; i++) {
            newStatus[i] = people[i].status;
        }
        
        // FIRST: Update A to I (Affected becomes Infected)
        for(int i = 0; i < numVertices; i++) {
            if(people[i].status == 'A') {
                newStatus[i] = 'I';
            }
        }
        
        // THEN: Check each infected person and spread to connected neighbors
        for(int i = 0; i < numVertices; i++) {
            if(people[i].status == 'I') {
                // Spread to all connected neighbors
                for(int neighbor : adj[i]) {
                    if(people[neighbor].status == 'C') {
                        newStatus[neighbor] = 'A'; // Affected
                    }
                }
            }
        }
        
        // Apply new statuses
        for(int i = 0; i < numVertices; i++) {
            people[i].status = newStatus[i];
        }
    }

    // Display status map
    void displayStatusMap(int day) {
        cout << "Day " << day << ": ";
        for(int i = 0; i < numVertices; i++) {
            cout << people[i].status << " ";
        }
        cout << endl;
    }
};

int main() {
    int numPeople;
    cout << "Enter number of people: ";
    cin >> numPeople;
    
    Graph g(numPeople);
    
    // Input each person's status
    cout << "\nEnter status for each person (C/A/I):\n";
    for(int i = 0; i < numPeople; i++) {
        char status;
        cout << "Person " << i << " - Status: ";
        cin >> status;
        g.addPerson(i, status);
    }
    
    // Input distances between consecutive people in line
    cout << "\nEnter distance from each person to the next (in meters):\n";
    for(int i = 0; i < numPeople - 1; i++) {
        int distance;
        cout << "Distance from Person " << i << " to Person " << (i+1) << ": ";
        cin >> distance;
        g.setDistanceToNext(i, distance);
    }
    
    cout << "\n--- 3-Day Simulation ---\n";
    
    // Day 1
    g.displayStatusMap(1);
    
    // Day 2
    g.spreadDisease();
    g.displayStatusMap(2);
    
    // Day 3
    g.spreadDisease();
    g.displayStatusMap(3);
    
    return 0;
}t