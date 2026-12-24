// Smart Bus Route Management System
// CSE 1290 - Software Development I (DOS Programming)
// Student: Samiul Arif Shovon | ID: 41250202801 | Section: 5C

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

const int MAX = 100;
const string FILE_NAME = "routes.txt";

struct Route {
    int id;
    string from;
    string to;
    string time;
    float fare;
    int seats;
};

Route routes[MAX];
int rc = 0;   // route count

// Load all routes from the file when the program starts
void load() {
    ifstream in(FILE_NAME.c_str());
    rc = 0;
    while (rc < MAX && in >> routes[rc].id >> routes[rc].from >> routes[rc].to
                          >> routes[rc].time >> routes[rc].fare >> routes[rc].seats) {
        rc++;
    }
    in.close();
}

// Save all routes to the file
void save() {
    ofstream out(FILE_NAME.c_str());
    for (int i = 0; i < rc; i++) {
        out << routes[i].id << " " << routes[i].from << " " << routes[i].to << " "
            << routes[i].time << " " << routes[i].fare << " " << routes[i].seats << endl;
    }
    out.close();
}

// Check if a route ID is already used
bool idExists(int id) {
    for (int i = 0; i < rc; i++) {
        if (routes[i].id == id) return true;
    }
    return false;
}

// Show all routes in a table
void showRoutes() {
    if (rc == 0) {
        cout << "Kono route nai.\n";
        return;
    }
    cout << "\n" << left << setw(4) << "ID" << setw(12) << "From" << setw(12) << "To"
         << setw(8) << "Time" << setw(6) << "Fare" << "Seats\n";
    cout << "------------------------------------------------\n";
    for (int i = 0; i < rc; i++) {
        cout << left << setw(4) << routes[i].id << setw(12) << routes[i].from
             << setw(12) << routes[i].to << setw(8) << routes[i].time
             << setw(6) << routes[i].fare << routes[i].seats << endl;
    }
}

// Add a new route
void addRoute() {
    if (rc >= MAX) {
        cout << "Array full! Aro route add kora jabe na.\n";
        return;
    }
    Route r;
    cout << "Route ID: ";
    cin >> r.id;
    if (idExists(r.id)) {
        cout << "ID already ache!\n";
        return;
    }
    cout << "From (space er jaigay _ din): ";
    cin >> r.from;
    cout << "To: ";
    cin >> r.to;
    cout << "Time (HH:MM): ";
    cin >> r.time;
    cout << "Fare (Tk): ";
    cin >> r.fare;
    cout << "Seats: ";
    cin >> r.seats;

    routes[rc] = r;
    rc++;
    save();
    cout << "Route added successfully.\n";
}

int main() {
    load();
    int choice;
    do {
        cout << "\n===== SMART BUS ROUTE MANAGEMENT =====\n";
        cout << "1. View Routes\n";
        cout << "2. Add Route\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        if (!(cin >> choice)) {
            if (cin.eof()) break;        // input closed
            cin.clear();                 // wrong input (letters)
            cin.ignore(1000, '\n');
            choice = -1;
        }
        switch (choice) {
            case 1: showRoutes(); break;
            case 2: addRoute(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    return 0;
}
