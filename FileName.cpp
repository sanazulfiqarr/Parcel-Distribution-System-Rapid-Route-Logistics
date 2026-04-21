#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <queue>
#include <algorithm>
using namespace std;

struct User {
    string username;
    string password;
    string type;
};

struct Parcel {
    int id;
    string sender;
    string receiver;
    string currentLocation;
    vector<string> route;
    double distance;
    string driver;
    double price;
    int expectedDays;
    bool delivered;
    double petrolCost;
};

struct Driver {
    string name;
    string contact;
};

map<string, User> users;
map<int, Parcel> parcels;
map<int, Parcel> deliveredParcels;
map<string, Driver> drivers;
unordered_map<string, unordered_map<string, double>> distances;
unordered_map<string, vector<string>> adj;

int parcelID = 1;
const int m = 100;
Parcel heap[m];
int heapSize = 0;
const double costPerLiter = 7;
const double deliveryChargePerKm = 10;
const double kmPerLiter = 1.5;
double revenue = 0;

double calculateDistance(const string& start, const string& end) {
    unordered_map<string, double> distance;
    for (const auto& pair : adj) {
        distance[pair.first] = INT_MAX;
    }
    distance[start] = 0;
    priority_queue<pair<double, string>, vector<pair<double, string>>, greater<pair<double, string>>> pq;
    pq.push({ 0, start });
    while (!pq.empty()) {
        double dist = pq.top().first;
        string node = pq.top().second;
        pq.pop();
        for (const auto& neighbor : adj[node]) {
            double newDist = dist + distances[node][neighbor];
            if (newDist < distance[neighbor]) {
                distance[neighbor] = newDist;
                pq.push({ newDist, neighbor });
            }
        }
    }
    return distance[end];
}

void heapify(int i) {
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int largest = i;
    if (left < heapSize && (heap[left].price > heap[largest].price)) {
        largest = left;
    }
    if (right < heapSize && (heap[right].price > heap[largest].price)) {
        largest = right;
    }
    if (largest != i) {
        swap(heap[i], heap[largest]);
        heapify(largest);
    }
}

void heapifySort(int i) {
    while (i != 0 && (heap[(i - 1) / 2].price < heap[i].price)) {
        swap(heap[(i - 1) / 2], heap[i]);
        i = (i - 1) / 2;
    }
}

void printRoute(const vector<string>& route) {
    for (const auto& location : route) {
        cout << location << " -> ";
    }
    cout << "Reached!" << endl;
}

double calculatePrice(double totalDistance) {
    double petrolRequired = totalDistance * costPerLiter / kmPerLiter;
    double deliveryCharge = totalDistance * deliveryChargePerKm;
    return deliveryCharge;
}

void revenueGenerated() {
    for (const auto& pair : deliveredParcels) {
        const Parcel& parcel = pair.second;
        double petrolRequired = parcel.distance / kmPerLiter;
        double petrolCost = petrolRequired * costPerLiter;
        revenue += (parcel.price - petrolCost);
    }
    cout << "\nTotal Revenue Generated Today: " << revenue << endl;
}

bool insertParcel(string sender, string receiver, string location) {
    if (heapSize == m) {
        cout << "Oops seems like we are full!\n Can't deliver anymore orders for the time being! Do try again later :)\nBye!!" << endl;
        return false;
    }
    if (adj.find(location) == adj.end()) {
        cout << "Oh no! We don't deliver to " << location << "! Please choose a valid delivery location!\n";
        return false;
    }
    double distance = calculateDistance("Warehouse", location);
    double price = calculatePrice(distance);
    double petrolRequired = distance / kmPerLiter;
    double petrolCost = petrolRequired * costPerLiter;
    int expectedDays = (heapSize / 5) + 1;
    vector<string> route = { "Warehouse", location };
    Parcel newParcel = { parcelID++, sender, receiver, "Warehouse", route, distance, "", price, expectedDays, false, petrolCost };
    parcels[newParcel.id] = newParcel;
    heap[heapSize] = newParcel;
    heapifySort(heapSize);
    heapSize++;
    return true;
}

void addEdge(const string& u, const string& v, double distance) {
    adj[u].push_back(v);
    adj[v].push_back(u);
    distances[u][v] = distance;
    distances[v][u] = distance;
}

void printGraph() {
    cout << "\nRoute Map:\n\n";
    for (const auto& pair : adj) {
        cout << pair.first << ": ";
        for (const auto& x : pair.second) {
            cout << x << " (" << distances[pair.first][x] << "km) ";
        }
        cout << endl;
    }
}

void logo() {
    cout << "\t    ************ Welcome To Rapid Route Logistics **********\n\n";
    cout << " \t\t\t_________________________________" << endl;
    cout << " \t\t\t|      Rapid Route Logistics    |" << endl;
    cout << " \t\t\t|_______________________________|" << endl;
    cout << " \t\t\t|_______________|_______________|" << endl;
    cout << " \t\t\t| _ _ _ _ _ _  _|_ _ _ _ _ _ _  |" << endl;
    cout << " \t\t\t| | | | |___ | | | |___ | | | | |" << endl;
    cout << " \t\t\t| | | | |___|| | | |___|| | | | |" << endl;
    cout << " \t\t\t| | | | |""\\""   | | | |""\\""   | | | | |" << endl;
    cout << " \t\t\t| | | | | ""\\""  | | | | ""\\""  | | | | |" << endl;
    cout << " \t\t\t| | | | |  ""\\"" | | | |  ""\\"" | | | | |" << endl;
    cout << " \t\t\t|_______________________________|" << endl << endl;
    cout << "\t\t     Your Friendly Parcel Delivery Service :)\n\n";
}

void login();
void customerMenu(const string& username);
void adminMenu();
void driverMenu(const string& username);

void customerLogin() {
    string username, password;
    cout << "\nEnter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;
    if (users.find(username) != users.end() && users[username].password == password && users[username].type == "customer") {
        customerMenu(username);
    }
    else {
        cout << "You seem like an outsider!:(\nRegister now to use our service!\n";
        login();
    }
}

void registerCustomer() {
    string username, password;
    cout << "\nEnter a username: ";
    cin >> username;
    cout << "Enter a password: ";
    cin >> password;
    users[username] = { username, password, "customer" };
    cout << "Woohoo!! You are now a part of our family! Lets login to start delivering!\n";
    login();
}

void trackParcel(const string& username) {
    int parcelId;
    cout << "\nEnter your parcel ID: ";
    cin >> parcelId;

    if (parcels.find(parcelId) != parcels.end()) {
        Parcel& parcel = parcels[parcelId];
        if (parcel.driver.empty()) {
            parcel.currentLocation = "Warehouse";
            cout << "Your driver buddy is doing his best to deliver your parcel ASAP!\nYou can check his details to contact him personally.\nHave a nice day!:)\n";
        }
        else {
            cout << "Your parcel is currently on its way! Currently it is at " << parcel.currentLocation << "\n";
        }
    }
    else if (deliveredParcels.find(parcelId) != deliveredParcels.end()) {
        cout << "Your parcel has been delivered! :)\nHave a nice day!\n";
    }
    else {
        cout << "Oh no! Are you sure you didn't use another parcel service? :(\n";
    }
    customerMenu(username);
}

vector<string> getShortestPath(const string& start, const string& end) {
    unordered_map<string, double> distance;
    unordered_map<string, string> parent;
    for (const auto& pair : adj) {
        distance[pair.first] = INT_MAX;
    }
    distance[start] = 0;
    priority_queue<pair<double, string>, vector<pair<double, string>>, greater<pair<double, string>>> pq;
    pq.push({ 0, start });
    while (!pq.empty()) {
        double dist = pq.top().first;
        string node = pq.top().second;
        pq.pop();
        for (const auto& neighbor : adj[node]) {
            double newDist = dist + distances[node][neighbor];
            if (newDist < distance[neighbor]) {
                distance[neighbor] = newDist;
                parent[neighbor] = node;
                pq.push({ newDist, neighbor });
            }
        }
    }
    if (distance[end] == INT_MAX) {
        cout << "No path found from " << start << " to " << end << endl;
        return {};
    }
    vector<string> route;
    for (string at = end; at != start; at = parent[at]) {
        route.push_back(at);
    }
    route.push_back(start);
    reverse(route.begin(), route.end());
    return route;
}

void printMap(int parcelId) {
    if (parcels.find(parcelId) != parcels.end()) {
        string start = "Warehouse";
        string end = parcels[parcelId].route.back();
        vector<string> route = getShortestPath(start, end);
        cout << "\nRoute for parcel " << parcelId << ":\n";
        printRoute(route);
    }
    else {
        cout << "Can't find the route you are trying to find :(\n";
    }
}

void viewDriverInfo(int parcelId) {
    if (parcels.find(parcelId) != parcels.end()) {
        string driverName = parcels[parcelId].driver;
        if (drivers.find(driverName) != drivers.end()) {
            cout << "\n---------------------------------------------------------\n";
            cout << "Your Driver Buddy is " << drivers[driverName].name << "\n";
            cout << "Contact him on " << drivers[driverName].contact << "\n";
            cout << "---------------------------------------------------------\n";
        }
        else {
            cout << "We will are assigning a driver to your parcel! Thank you for your patience :)\n";
        }
    }
    else {
        cout << "Oh no! Are you sure you didn't use other parcel service? :(\n";
    }
}

void viewReceipt(int parcelId) {
    if (parcels.find(parcelId) != parcels.end()) {
        cout << "\n---------------------------------------------------------\n";
        cout << "Parcel ID: " << parcelId << "\n";
        cout << "Sender: " << parcels[parcelId].sender << "\n";
        cout << "Receiver: " << parcels[parcelId].receiver << "\n";
        cout << "Delivery Charges: Rs." << parcels[parcelId].price << "\n";
        cout << "Expected Delivery Days: " << parcels[parcelId].expectedDays << "\n";
        if (parcels[parcelId].expectedDays >= 3) {
            cout << "Dont worry we will try our best to deliver ASAP :)\n";
        }
        cout << "---------------------------------------------------------\n";
    }
    else {
        cout << "Oh no! Are you sure you didn't use other parcel service? :(\n";
    }
}

void editParcel(const string& username) {
    int parcelId;
    cout << "\nEnter your parcel ID: ";
    cin >> parcelId;
    if (parcels.find(parcelId) != parcels.end()) {
        string newLocation;
        cout << "Enter new delivery location: ";
        cin >> newLocation;
        parcels[parcelId].route.back() = newLocation;
        double newDistance = calculateDistance("Warehouse", newLocation);
        parcels[parcelId].distance = newDistance;
        parcels[parcelId].price = calculatePrice(newDistance);
        parcels[parcelId].expectedDays = (heapSize / 5) + 1;
        cout << "Your parcel destination was updated! Thank you for informing us!:)\n";
        cout << "Your new location is: " << newLocation;
        cout << "\nYour new Delivery Charges Are: " << parcels[parcelId].price;
        cout << "\nYou may recive youor parcel in " << parcels[parcelId].expectedDays << " days!\n";
    }
    else {
        cout << "Oh no! Are you sure you didn't use other parcel service? :(\n";
    }
    customerMenu(username);
}

void viewPastOrdersAdmin() {
    if (deliveredParcels.empty()) {
        cout << "\nNo past orders!\n";
    }
    else {
        cout << "\nPast Orders:\n";
        for (const auto& pair : deliveredParcels) {
            const Parcel& parcel = pair.second;
            cout << "Parcel ID: " << parcel.id << ", Sender: " << parcel.sender
                << ", Receiver: " << parcel.receiver << ", Delivered: " << (parcel.delivered ? "Yes" : "No") << "\n";
        }
    }
}

void viewPastOrdersCustomer(const string& username) {
    bool hasOrders = false;
    cout << "\nYour Past Orders:\n";
    for (const auto& pair : deliveredParcels) {
        const Parcel& parcel = pair.second;
        if (parcel.sender == username) {
            cout << "Parcel ID: " << parcel.id << ", Receiver: " << parcel.receiver
                << ", Delivered: " << (parcel.delivered ? "Yes" : "No") << "\n";
            hasOrders = true;
        }
    }
    if (!hasOrders) {
        cout << "You have no past orders!\n";
    }
}

void customerMenu(const string& username) {
    int choice;
    while (true) {
        cout << "\nCustomer Menu\n";
        cout << "1. Insert Parcel\n";
        cout << "2. Track Parcel\n";
        cout << "3. Edit Parcel\n";
        cout << "4. Print Route Map\n";
        cout << "5. View Driver Info\n";
        cout << "6. View Receipt\n";
        cout << "7. View Past Orders\n";
        cout << "0. Logout\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
        case 1:
        {
            string receiver, location;
            cout << "\nEnter receiver name: ";
            cin >> receiver;
            cout << "Enter delivery location: ";
            cin >> location;
            bool success = insertParcel(username, receiver, location);
            if (success) {
                int parcelId = parcelID - 1;
                viewReceipt(parcelId);
            }
            break;
        }
        case 2:
            trackParcel(username);
            break;
        case 3:
            editParcel(username);
            break;
        case 4:
        {
            int parcelId;
            cout << "\nEnter your parcel ID: ";
            cin >> parcelId;
            printMap(parcelId);
            break;
        }
        case 5:
        {
            int parcelId;
            cout << "\nEnter your parcel ID: ";
            cin >> parcelId;
            viewDriverInfo(parcelId);
            break;
        }
        case 6:
        {
            int parcelId;
            cout << "\nEnter your parcel ID: ";
            cin >> parcelId;
            viewReceipt(parcelId);
            break;
        }
        case 7:
            viewPastOrdersCustomer(username);
            break;
        case 0:
            login();
            break;
        default:
            cout << "_ _\n";
            cout << " _   Choose an option from the menu please!\n";
        }
    }
}

void adminLogin() {
    string username, password;
    cout << "\nEnter admin username: ";
    cin >> username;
    cout << "Enter admin password: ";
    cin >> password;
    if (username == "admin" && password == "pass") {
        adminMenu();
    }
    else {
        cout << "Who are you? You sus!\n";
        login();
    }
}

void addDriver() {
    string name, contact;
    cout << "\nEnter driver's name: ";
    cin >> name;
    cout << "Enter driver's contact: ";
    cin >> contact;
    drivers[name] = { name, contact };
    cout << "Driver added successfully! Password for " << name << " is pass.\n";
}

void printDrivers() {
    cout << "\n_____________________________________\n";
    cout << "Drivers:\n";
    for (const auto& pair : drivers) {
        cout << "Name: " << pair.second.name << ", Contact: " << pair.second.contact << "\n";
    }
    cout << "_____________________________________\n";
}

void assignDriver() {
    int parcelId;
    string driverName;
    cout << "\nEnter parcel ID: ";
    cin >> parcelId;
    cout << "Enter driver name: ";
    cin >> driverName;
    if (parcels.find(parcelId) != parcels.end() && drivers.find(driverName) != drivers.end()) {
        parcels[parcelId].driver = driverName;
        cout << "Driver assigned successfully!\n";
    }
    else {
        cout << "Ah oh! Parcel or driver not found!\n";
    }
}

void showAssignedParcels(const string& driverName) {
    cout << "\n---------------------------------------------------------\n";
    cout << "Parcels assigned to you:\n";
    for (const auto& pair : parcels) {
        const Parcel& parcel = pair.second;
        if (parcel.driver == driverName) {
            cout << "Parcel ID: " << parcel.id << "\n";
            cout << "Sender: " << parcel.sender << "\n";
            cout << "Receiver: " << parcel.receiver << "\n";
            cout << "Current Location: " << parcel.currentLocation << "\n";
            cout << "Route: ";
            printMap(parcel.id);
            cout << "Distance: " << parcel.distance << " km\n";
            cout << "---------------------------------------------------------\n";
        }
    }
    driverMenu(driverName);
}

void viewAllParcels() {
    cout << "\n_____________________________________";
    cout << "\nAll Parcels:\n";
    for (const auto& pair : parcels) {
        cout << "Parcel ID: " << pair.second.id << ", Sender: " << pair.second.sender << ", Receiver: " << pair.second.receiver << "\n";
    }
    cout << "_____________________________________\n";
}

void deleteDriver() {
    string driverName;
    cout << "\nEnter driver name to delete: ";
    cin >> driverName;

    if (drivers.find(driverName) != drivers.end()) {
        drivers.erase(driverName);
        users.erase(driverName);
        cout << "Driver " << driverName << " deleted successfully.\n";
    }
    else {
        cout << "Driver not found!\n";
    }
}

void adminMenu() {
    int choice;
    do {
        cout << "\nAdmin Menu\n";
        cout << "1. Add Driver\n";
        cout << "2. Assign Driver\n";
        cout << "3. View All Parcels\n";
        cout << "4. View All Drivers\n";
        cout << "5. View Past Orders\n";
        cout << "6. Delete a driver\n";
        cout << "0. Logout\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
        case 1:
            addDriver();
            break;
        case 2:
            assignDriver();
            break;
        case 3:
            viewAllParcels();
            break;
        case 4:
            printDrivers();
            break;
        case 5:
            viewPastOrdersAdmin();
            break;
        case 6:
            deleteDriver();
            break;
        case 0:
            revenueGenerated();
            cout << "Logging out....\n";
            login();
            break;
        default:
            cout << "Invalid Choice!\n";
            adminMenu();
        }
    } while (choice != 0);
}

void driverLogin() {
    string name, password;
    cout << "\nEnter username: ";
    cin >> name;
    cout << "Enter password: ";
    cin >> password;
    if (users.find(name) != users.end() && password == "pass" && users[name].type == "driver") {
        driverMenu(name);
    }
    else {
        cout << "Invalid credentials!\n";
        login();
    }
}

void markParcelAsDelivered(const string& driverName) {
    int parcelId;
    cout << "\nEnter the parcel ID to mark as delivered: ";
    cin >> parcelId;
    if (parcels.find(parcelId) != parcels.end() && parcels[parcelId].driver == driverName) {
        Parcel& parcel = parcels[parcelId];
        parcel.delivered = true;
        deliveredParcels[parcelId] = parcel;
        parcels.erase(parcelId);
        cout << "Parcel ID " << parcelId << " marked as delivered.\n";
    }
    else {
        cout << "Invalid parcel ID or you are not authorized to deliver this parcel.\n";
    }
    driverMenu(driverName);
}

void driverMenu(const string& username) {
    int choice;
    cout << "\nDriver Menu:\n";
    cout << "1. Show Assigned Parcels\n2. Mark Parcel as Delivered\n3. Logout\n";
    cout << "Enter your choice: ";
    cin >> choice;
    switch (choice) {
    case 1:
        showAssignedParcels(username);
        break;
    case 2:
        markParcelAsDelivered(username);
        break;
    case 3:
        cout << "Logged out successfully.\n";
        login();
        break;
    default:
        cout << "Invalid choice. Please try again.\n";
        driverMenu(username);
    }
}

void login() {
    int choice;
    do
    {
        cout << "\nChoose an option to continue\n";
        cout << "1. Customer Login\n";
        cout << "2. Customer Register\n";
        cout << "3. Admin Login\n";
        cout << "4. Driver Login\n";
        cout << "0. Exit\n";
        cout << "\nEnter your choice: ";
        cin >> choice;
        switch (choice) {
        case 1:
            customerLogin();
            break;
        case 2:
            registerCustomer();
            break;
        case 3:
            adminLogin();
            break;
        case 4:
            driverLogin();
            break;
        case 0:
            cout << "Exiting......";
            break;
        default:
            cout << "Ah oh! Wrong option!\n";
            login();
        }
    } while (choice != 0);
}

int main() {
    logo();
    addEdge("Warehouse", "Karimabad", 2);
    addEdge("Karimabad", "Landhi", 3);
    addEdge("Landhi", "Clifton", 5);
    addEdge("Clifton", "PECHS", 7);
    addEdge("PECHS", "Fedral-B", 8.1);
    addEdge("Fedral-B", "Saddar", 9);
    addEdge("Saddar", "Korangi", 10);
    addEdge("Korangi", "Gulshan", 10.5);
    addEdge("Gulshan", "Malir", 11);
    addEdge("Malir", "Askari", 11.2);
    addEdge("Askari", "Gulistan-e-Jauhar", 12);
    addEdge("Gulistan-e-Jauhar", "DHA", 12.1);
    addEdge("DHA", "Town", 15);
    users["Abdul"] = { "Abdul", "pass", "driver" };
    users["Shahid"] = { "Shahid", "pass", "driver" };
    drivers["Abdul"] = { "Abdul", "1234567890" };
    drivers["Shahid"] = { "Shahid", "0987654321" };
    login();
    return 0;
}