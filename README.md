# Parcel-Distribution-System-Rapid-Route-Logistics

This project implements a **Parcel Distribution System** named **"Rapid Route Logistics"** using C++. It provides a console‑based application for customers, administrators, and drivers to manage parcel deliveries efficiently. Key features include dynamic distance calculation (Dijkstra’s algorithm), heap‑based priority queue for parcel management, real‑time tracking, driver assignment, and route optimization.

## Table of Contents
- [Overview](#overview)
- [Features](#features)
- [Workflow](#workflow)
- [Data Structures & Algorithms Used](#data-structures--algorithms-used)
- [Installation & Compilation](#installation--compilation)
- [Usage](#usage)
- [Code Highlights](#code-highlights)
- [Sample Output](#sample-output)
- [Conclusion](#conclusion)
- [References](#references)
- [License](#license)

## Overview
Traditional parcel delivery systems often face challenges like inefficient route planning, lack of real‑time tracking, and manual management. **Rapid Route Logistics** addresses these problems by providing:

- User authentication for three roles: **Customer**, **Admin**, **Driver**.
- Parcel insertion with automatic price and expected delivery days calculation.
- Shortest path calculation using **Dijkstra’s algorithm**.
- Parcel prioritisation using a **max‑heap** (based on parcel price).
- Route maps and tracking for customers.
- Driver management and assignment by admin.
- Past order history and revenue reporting.

The system is built entirely in C++ using standard libraries and runs in a terminal/console environment.

## Features

### Customer
- Register / Login
- Insert a parcel (sender, receiver, destination location)
- Track parcel status
- Edit parcel details
- Print route map (shortest path from warehouse to destination)
- View assigned driver information
- View receipt (price, expected delivery days, petrol cost)
- View past orders

### Admin
- Add a new driver
- Assign a parcel to a driver
- View all parcels (pending / assigned / delivered)
- View all drivers
- View past orders (history)
- Delete a driver

### Driver
- Login
- Show assigned parcels
- Mark a parcel as delivered (updates status)

## Workflow

```
Login Screen
├── 1. Customer Login
├── 2. Customer Register
├── 3. Admin Login
├── 4. Driver Login
└── 0. Exit
```

Each role then sees a dedicated menu with role‑specific operations (see report for detailed menus).

## Data Structures & Algorithms Used

| Concept | Application |
|---------|-------------|
| **Graph (adjacency list)** | Stores locations (nodes) and distances between them (edges) |
| **Dijkstra’s Algorithm** | Finds the shortest path from warehouse to any delivery location |
| **Max‑Heap (priority queue)** | Manages parcels – parcels with higher price are prioritised |
| **Hash maps (`unordered_map`)** | Store user credentials, parcels by ID, adjacency lists, distances |
| **Vectors** | Store heap array, route sequences, dynamic collections |
| **Custom `heapify` & `heapifySort`** | Maintain heap property after insertion |

## Installation & Compilation

### Requirements
- C++ compiler (g++, clang++, or MSVC)
- C++11 or later
- Terminal / Command Prompt

### Compilation (using g++)
```bash
g++ -o parcel_system main.cpp -std=c++11
```

### Run
```bash
./parcel_system   # Linux/macOS
parcel_system.exe # Windows
```

## Usage

1. **Start the program** – you see the login/register screen.
2. **Customer**:
   - Register a new account or login.
   - Insert a parcel – the system calculates distance (Dijkstra), price, expected days, and adds it to the heap.
   - Track, edit, view route, driver info, receipt, or past orders.
3. **Admin**:
   - Login with admin credentials.
   - Add/delete drivers, assign parcels to drivers, view all parcels/drivers/orders.
4. **Driver**:
   - Login with driver credentials.
   - View assigned parcels and mark them as delivered.

All data is stored in memory (no external database) – the program uses STL containers.

## Code Highlights

### Dijkstra’s Algorithm for Shortest Path
```cpp
double calculateDistance(const string& start, const string& end) {
    unordered_map<string, double> distance;
    for (const auto& pair : adj) distance[pair.first] = INT_MAX;
    distance[start] = 0;
    priority_queue<pair<double, string>, vector<pair<double, string>>, greater<>> pq;
    pq.push({0, start});
    while (!pq.empty()) {
        double dist = pq.top().first;
        string node = pq.top().second;
        pq.pop();
        for (const auto& neighbor : adj[node]) {
            double newDist = dist + distances[node][neighbor];
            if (newDist < distance[neighbor]) {
                distance[neighbor] = newDist;
                pq.push({newDist, neighbor});
            }
        }
    }
    return distance[end];
}
```

### Heap (Priority Queue) for Parcel Management
```cpp
void heapify(int i) {
    int left = 2*i + 1, right = 2*i + 2, largest = i;
    if (left < heapSize && heap[left].price > heap[largest].price) largest = left;
    if (right < heapSize && heap[right].price > heap[largest].price) largest = right;
    if (largest != i) {
        swap(heap[i], heap[largest]);
        heapify(largest);
    }
}

void heapifySort(int i) {
    while (i != 0 && heap[(i-1)/2].price < heap[i].price) {
        swap(heap[(i-1)/2], heap[i]);
        i = (i-1)/2;
    }
}
```

### Parcel Insertion with Dynamic Distance & Pricing
```cpp
bool insertParcel(string sender, string receiver, string location) {
    if (heapSize == m) { /* heap full */ return false; }
    if (adj.find(location) == adj.end()) { /* invalid location */ return false; }
    double distance = calculateDistance("Warehouse", location);
    double price = calculatePrice(distance);
    double petrolCost = (distance / kmPerLiter) * costPerLiter;
    int expectedDays = (heapSize / 5) + 1;
    vector<string> route = getShortestPath("Warehouse", location);
    Parcel newParcel = { parcelID++, sender, receiver, "Warehouse", route, distance, "", price, expectedDays, false, petrolCost };
    parcels[newParcel.id] = newParcel;
    heap[heapSize] = newParcel;
    heapifySort(heapSize);
    heapSize++;
    return true;
}
```

## Sample Output

*(Images from the report show login screens, customer menus, parcel insertion, route maps, driver views, etc.)*

Example console interaction:
```
===== Rapid Route Logistics =====
1. Customer Login
2. Customer Register
3. Admin Login
4. Driver Login
0. Exit
Choice: 1

Enter username: kinza
Enter password: ****
Login successful!

===== Customer Menu =====
1. Insert Parcel
2. Track Parcel
3. Edit Parcel
4. Print Route Map
5. View Driver Info
6. View Receipt
7. View Past Orders
0. Logout
```

## Conclusion

The **Rapid Route Logistics** system successfully demonstrates how data structures (graphs, heaps, hash maps) and algorithms (Dijkstra’s shortest path, heapify) can solve real‑world logistics problems. It provides an efficient, role‑based platform for parcel management, route optimisation, and tracking. Future enhancements could include real‑time traffic integration, a GUI, and persistent storage using databases.

## References

- [Priority Queue in Data Structure – Simplilearn](https://www.simplilearn.com/tutorials/data-structure-tutorial/priority-queue-in-data-structure)
- [Dijkstra's Algorithm – W3Schools](https://www.w3schools.com/dsa/dsa_algo_graphs_dijkstra.php)
- [Graph Data Structure – GeeksforGeeks](https://www.geeksforgeeks.org/graph-data-structure-and-algorithms/)

