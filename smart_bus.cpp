#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <climits>
#include <cstdlib>
using namespace std;

struct Bus {
    int id;
    string type;
    int seats;
    string driver;
    int routeId;
    string departure;
};

struct Route {
    int id;
    string from, to;
    float distance, fare;
};

struct Ticket {
    int id;
    int busId;
    string passenger;
    int seatNo;
};

vector<Bus> buses;
vector<Route> routes;
vector<Ticket> tickets;

const string BUS_FILE = "buses.txt";
const string ROUTE_FILE = "routes.txt";
const string TICKET_FILE = "tickets.txt";
const string ADMIN_PASS = "admin123";

string inputStr(const string& msg) {
    string s;
    cout << msg;
    if (!getline(cin, s)) {
        cout << "\nInput closed. Exiting.\n";
        exit(0);
    }
    return s;
}

int inputInt(const string& msg) {
    while (true) {
        string s = inputStr(msg);
        try {
            return stoi(s);
        } catch (...) {
            cout << "Invalid number, abar try korun.\n";
        }
    }
}

float inputFloat(const string& msg) {
    while (true) {
        string s = inputStr(msg);
        try {
            return stof(s);
        } catch (...) {
            cout << "Invalid number, abar try korun.\n";
        }
    }
}

vector<string> split(const string& line, char d) {
    vector<string> parts;
    string item;
    stringstream ss(line);
    while (getline(ss, item, d)) parts.push_back(item);
    return parts;
}

void saveAll() {
    ofstream b(BUS_FILE), r(ROUTE_FILE), t(TICKET_FILE);
    for (auto& x : buses)
        b << x.id << '|' << x.type << '|' << x.seats << '|' << x.driver << '|'
          << x.routeId << '|' << x.departure << '\n';
    for (auto& x : routes)
        r << x.id << '|' << x.from << '|' << x.to << '|' << x.distance << '|' << x.fare << '\n';
    for (auto& x : tickets)
        t << x.id << '|' << x.busId << '|' << x.passenger << '|' << x.seatNo << '\n';
}

void loadAll() {
    string line;
    ifstream b(BUS_FILE);
    while (getline(b, line)) {
        auto p = split(line, '|');
        if (p.size() < 6) continue;
        buses.push_back({stoi(p[0]), p[1], stoi(p[2]), p[3], stoi(p[4]), p[5]});
    }
    ifstream r(ROUTE_FILE);
    while (getline(r, line)) {
        auto p = split(line, '|');
        if (p.size() < 5) continue;
        routes.push_back({stoi(p[0]), p[1], p[2], stof(p[3]), stof(p[4])});
    }
    ifstream t(TICKET_FILE);
    while (getline(t, line)) {
        auto p = split(line, '|');
        if (p.size() < 4) continue;
        tickets.push_back({stoi(p[0]), stoi(p[1]), p[2], stoi(p[3])});
    }
}

int nextId(int maxId) { return maxId + 1; }

int findBus(int id) {
    for (size_t i = 0; i < buses.size(); i++)
        if (buses[i].id == id) return i;
    return -1;
}

int findRoute(int id) {
    for (size_t i = 0; i < routes.size(); i++)
        if (routes[i].id == id) return i;
    return -1;
}

int bookedSeats(int busId) {
    int c = 0;
    for (auto& t : tickets)
        if (t.busId == busId) c++;
    return c;
}

bool seatTaken(int busId, int seat) {
    for (auto& t : tickets)
        if (t.busId == busId && t.seatNo == seat) return true;
    return false;
}

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

void addRoute() {
    Route r;
    int maxId = 0;
    for (auto& x : routes) maxId = max(maxId, x.id);
    r.id = nextId(maxId);
    r.from = inputStr("Start stop: ");
    r.to = inputStr("Destination stop: ");
    r.distance = inputFloat("Distance (km): ");
    r.fare = inputFloat("Fare (Tk): ");
    routes.push_back(r);
    saveAll();
    cout << "Route added. ID = " << r.id << "\n";
}

void viewRoutes() {
    if (routes.empty()) {
        cout << "Kono route nai.\n";
        return;
    }
    cout << "\nID  From -> To  | Distance | Fare\n";
    cout << "-------------------------------------\n";
    for (auto& r : routes)
        cout << r.id << "   " << r.from << " -> " << r.to << " | " << r.distance
             << " km | " << r.fare << " Tk\n";
}

void deleteRoute() {
    int id = inputInt("Delete korar Route ID: ");
    int i = findRoute(id);
    if (i == -1) {
        cout << "Route paoa jay nai.\n";
        return;
    }
    routes.erase(routes.begin() + i);
    saveAll();
    cout << "Route deleted.\n";
}

void addBus() {
    if (routes.empty()) {
        cout << "Age ekta route add korun.\n";
        return;
    }
    Bus b;
    int maxId = 0;
    for (auto& x : buses) maxId = max(maxId, x.id);
    b.id = nextId(maxId);
    b.type = inputStr("Bus type (AC/Non-AC): ");
    b.seats = inputInt("Total seats: ");
    b.driver = inputStr("Driver name: ");
    viewRoutes();
    b.routeId = inputInt("Route ID: ");
    if (findRoute(b.routeId) == -1) {
        cout << "Invalid route ID.\n";
        return;
    }
    b.departure = inputStr("Departure time (e.g. 08:30): ");
    buses.push_back(b);
    saveAll();
    cout << "Bus added. ID = " << b.id << "\n";
}

void viewBuses() {
    if (buses.empty()) {
        cout << "Kono bus nai.\n";
        return;
    }

    vector<Bus> sorted = buses;
    sort(sorted.begin(), sorted.end(),
         [](const Bus& a, const Bus& b) { return a.departure < b.departure; });

    cout << "\nID | Type | Route | Departure | Driver | Seats (available/total)\n";
    cout << "-----------------------------------------------------------------\n";
    for (auto& b : sorted) {
        int ri = findRoute(b.routeId);
        string rn = (ri == -1) ? "N/A" : routes[ri].from + "->" + routes[ri].to;
        cout << b.id << " | " << b.type << " | " << rn << " | " << b.departure << " | "
             << b.driver << " | " << (b.seats - bookedSeats(b.id)) << "/" << b.seats << "\n";
    }
}

void deleteBus() {
    int id = inputInt("Delete korar Bus ID: ");
    int i = findBus(id);
    if (i == -1) {
        cout << "Bus paoa jay nai.\n";
        return;
    }
    buses.erase(buses.begin() + i);

    tickets.erase(remove_if(tickets.begin(), tickets.end(),
                            [id](const Ticket& t) { return t.busId == id; }),
                  tickets.end());
    saveAll();
    cout << "Bus deleted.\n";
}

void searchByDestination() {
    string dest = toLower(inputStr("Destination likhun: "));
    bool found = false;
    for (auto& b : buses) {
        int ri = findRoute(b.routeId);
        if (ri == -1) continue;
        if (toLower(routes[ri].to).find(dest) != string::npos) {
            cout << "Bus " << b.id << " | " << routes[ri].from << "->" << routes[ri].to
                 << " | " << b.departure << " | " << b.type << " | Fare: " << routes[ri].fare
                 << " Tk | Seats left: " << (b.seats - bookedSeats(b.id)) << "\n";
            found = true;
        }
    }
    if (!found) cout << "Kono bus paoa jay nai.\n";
}

void bookTicket() {
    viewBuses();
    int busId = inputInt("\nBus ID select korun: ");
    int bi = findBus(busId);
    if (bi == -1) {
        cout << "Invalid bus.\n";
        return;
    }
    int left = buses[bi].seats - bookedSeats(busId);
    if (left <= 0) {
        cout << "Seat full! Onno bus try korun.\n";
        return;
    }

    cout << "Available seats: ";
    for (int s = 1; s <= buses[bi].seats; s++)
        if (!seatTaken(busId, s)) cout << s << " ";
    cout << "\n";

    int seat = inputInt("Seat no: ");
    if (seat < 1 || seat > buses[bi].seats || seatTaken(busId, seat)) {
        cout << "Seat invalid ba already booked.\n";
        return;
    }

    Ticket t;
    int maxId = 0;
    for (auto& x : tickets) maxId = max(maxId, x.id);
    t.id = nextId(maxId);
    t.busId = busId;
    t.passenger = inputStr("Passenger name: ");
    t.seatNo = seat;
    tickets.push_back(t);
    saveAll();

    int ri = findRoute(buses[bi].routeId);
    cout << "\n===== TICKET =====\n";
    cout << "Ticket ID : " << t.id << "\n";
    cout << "Passenger : " << t.passenger << "\n";
    cout << "Bus       : " << busId << " (" << buses[bi].type << ")\n";
    if (ri != -1) {
        cout << "Route     : " << routes[ri].from << " -> " << routes[ri].to << "\n";
        cout << "Fare      : " << routes[ri].fare << " Tk\n";
    }
    cout << "Seat      : " << seat << "\n";
    cout << "Departure : " << buses[bi].departure << "\n";
    cout << "==================\n";
}

void cancelTicket() {
    int id = inputInt("Cancel korar Ticket ID: ");
    for (size_t i = 0; i < tickets.size(); i++) {
        if (tickets[i].id == id) {
            tickets.erase(tickets.begin() + i);
            saveAll();
            cout << "Ticket cancelled.\n";
            return;
        }
    }
    cout << "Ticket paoa jay nai.\n";
}

void viewTickets() {
    if (tickets.empty()) {
        cout << "Kono ticket nai.\n";
        return;
    }
    cout << "\nTicketID | BusID | Passenger | Seat\n";
    for (auto& t : tickets)
        cout << t.id << " | " << t.busId << " | " << t.passenger << " | " << t.seatNo << "\n";
}

void shortestPath() {
    if (routes.empty()) {
        cout << "Kono route nai.\n";
        return;
    }

    map<string, int> idx;
    vector<string> names;
    for (auto& r : routes) {
        for (const string& s : {r.from, r.to}) {
            if (!idx.count(s)) {
                idx[s] = names.size();
                names.push_back(s);
            }
        }
    }
    int n = names.size();
    vector<vector<pair<int, float>>> adj(n);
    for (auto& r : routes) {
        int a = idx[r.from], b = idx[r.to];
        adj[a].push_back({b, r.distance});
        adj[b].push_back({a, r.distance});
    }

    string s = inputStr("From stop: ");
    string d = inputStr("To stop: ");
    if (!idx.count(s) || !idx.count(d)) {
        cout << "Stop paoa jay nai. (Exact naam likhun)\n";
        return;
    }
    int src = idx[s], dst = idx[d];

    const float INF = 1e9;
    vector<float> dist(n, INF);
    vector<int> prev(n, -1);
    vector<bool> done(n, false);
    dist[src] = 0;

    for (int it = 0; it < n; it++) {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!done[i] && (u == -1 || dist[i] < dist[u])) u = i;
        if (u == -1 || dist[u] == INF) break;
        done[u] = true;
        for (auto& e : adj[u]) {
            if (dist[u] + e.second < dist[e.first]) {
                dist[e.first] = dist[u] + e.second;
                prev[e.first] = u;
            }
        }
    }

    if (dist[dst] == INF) {
        cout << "Duita stop er moddhe kono path nai.\n";
        return;
    }
    vector<int> path;
    for (int v = dst; v != -1; v = prev[v]) path.push_back(v);
    reverse(path.begin(), path.end());

    cout << "Shortest path: ";
    for (size_t i = 0; i < path.size(); i++) {
        cout << names[path[i]];
        if (i + 1 < path.size()) cout << " -> ";
    }
    cout << "\nTotal distance: " << dist[dst] << " km\n";
}

void adminMenu() {
    string pass = inputStr("Admin password: ");
    if (pass != ADMIN_PASS) {
        cout << "Wrong password!\n";
        return;
    }
    int ch;
    do {
        cout << "\n--- ADMIN PANEL ---\n"
             << "1. Add Route\n2. View Routes\n3. Delete Route\n"
             << "4. Add Bus\n5. View Buses\n6. Delete Bus\n"
             << "7. View All Tickets\n0. Back\n";
        ch = inputInt("Choice: ");
        switch (ch) {
            case 1: addRoute(); break;
            case 2: viewRoutes(); break;
            case 3: deleteRoute(); break;
            case 4: addBus(); break;
            case 5: viewBuses(); break;
            case 6: deleteBus(); break;
            case 7: viewTickets(); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
}

void passengerMenu() {
    int ch;
    do {
        cout << "\n--- PASSENGER MENU ---\n"
             << "1. View Buses\n2. Search by Destination\n3. Book Ticket\n"
             << "4. Cancel Ticket\n5. Shortest Route Finder\n0. Back\n";
        ch = inputInt("Choice: ");
        switch (ch) {
            case 1: viewBuses(); break;
            case 2: searchByDestination(); break;
            case 3: bookTicket(); break;
            case 4: cancelTicket(); break;
            case 5: shortestPath(); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
}

int main() {
    loadAll();
    int ch;
    do {
        cout << "\n=====================================\n"
             << "  SMART BUS ROUTE MANAGEMENT SYSTEM\n"
             << "=====================================\n"
             << "1. Admin Login\n2. Passenger\n0. Exit\n";
        ch = inputInt("Choice: ");
        switch (ch) {
            case 1: adminMenu(); break;
            case 2: passengerMenu(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
    saveAll();
    return 0;
}#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <climits>
#include <cstdlib>
using namespace std;

struct Bus {
    int id;
    string type;
    int seats;
    string driver;
    int routeId;
    string departure;
};

struct Route {
    int id;
    string from, to;
    float distance, fare;
};

struct Ticket {
    int id;
    int busId;
    string passenger;
    int seatNo;
};

vector<Bus> buses;
vector<Route> routes;
vector<Ticket> tickets;

const string BUS_FILE = "buses.txt";
const string ROUTE_FILE = "routes.txt";
const string TICKET_FILE = "tickets.txt";
const string ADMIN_PASS = "admin123";

string inputStr(const string& msg) {
    string s;
    cout << msg;
    if (!getline(cin, s)) {
        cout << "\nInput closed. Exiting.\n";
        exit(0);
    }
    return s;
}

int inputInt(const string& msg) {
    while (true) {
        string s = inputStr(msg);
        try {
            return stoi(s);
        } catch (...) {
            cout << "Invalid number, abar try korun.\n";
        }
    }
}

float inputFloat(const string& msg) {
    while (true) {
        string s = inputStr(msg);
        try {
            return stof(s);
        } catch (...) {
            cout << "Invalid number, abar try korun.\n";
        }
    }
}

vector<string> split(const string& line, char d) {
    vector<string> parts;
    string item;
    stringstream ss(line);
    while (getline(ss, item, d)) parts.push_back(item);
    return parts;
}

void saveAll() {
    ofstream b(BUS_FILE), r(ROUTE_FILE), t(TICKET_FILE);
    for (auto& x : buses)
        b << x.id << '|' << x.type << '|' << x.seats << '|' << x.driver << '|'
          << x.routeId << '|' << x.departure << '\n';
    for (auto& x : routes)
        r << x.id << '|' << x.from << '|' << x.to << '|' << x.distance << '|' << x.fare << '\n';
    for (auto& x : tickets)
        t << x.id << '|' << x.busId << '|' << x.passenger << '|' << x.seatNo << '\n';
}

void loadAll() {
    string line;
    ifstream b(BUS_FILE);
    while (getline(b, line)) {
        auto p = split(line, '|');
        if (p.size() < 6) continue;
        buses.push_back({stoi(p[0]), p[1], stoi(p[2]), p[3], stoi(p[4]), p[5]});
    }
    ifstream r(ROUTE_FILE);
    while (getline(r, line)) {
        auto p = split(line, '|');
        if (p.size() < 5) continue;
        routes.push_back({stoi(p[0]), p[1], p[2], stof(p[3]), stof(p[4])});
    }
    ifstream t(TICKET_FILE);
    while (getline(t, line)) {
        auto p = split(line, '|');
        if (p.size() < 4) continue;
        tickets.push_back({stoi(p[0]), stoi(p[1]), p[2], stoi(p[3])});
    }
}

int nextId(int maxId) { return maxId + 1; }

int findBus(int id) {
    for (size_t i = 0; i < buses.size(); i++)
        if (buses[i].id == id) return i;
    return -1;
}

int findRoute(int id) {
    for (size_t i = 0; i < routes.size(); i++)
        if (routes[i].id == id) return i;
    return -1;
}

int bookedSeats(int busId) {
    int c = 0;
    for (auto& t : tickets)
        if (t.busId == busId) c++;
    return c;
}

bool seatTaken(int busId, int seat) {
    for (auto& t : tickets)
        if (t.busId == busId && t.seatNo == seat) return true;
    return false;
}

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

void addRoute() {
    Route r;
    int maxId = 0;
    for (auto& x : routes) maxId = max(maxId, x.id);
    r.id = nextId(maxId);
    r.from = inputStr("Start stop: ");
    r.to = inputStr("Destination stop: ");
    r.distance = inputFloat("Distance (km): ");
    r.fare = inputFloat("Fare (Tk): ");
    routes.push_back(r);
    saveAll();
    cout << "Route added. ID = " << r.id << "\n";
}

void viewRoutes() {
    if (routes.empty()) {
        cout << "Kono route nai.\n";
        return;
    }
    cout << "\nID  From -> To  | Distance | Fare\n";
    cout << "-------------------------------------\n";
    for (auto& r : routes)
        cout << r.id << "   " << r.from << " -> " << r.to << " | " << r.distance
             << " km | " << r.fare << " Tk\n";
}

void deleteRoute() {
    int id = inputInt("Delete korar Route ID: ");
    int i = findRoute(id);
    if (i == -1) {
        cout << "Route paoa jay nai.\n";
        return;
    }
    routes.erase(routes.begin() + i);
    saveAll();
    cout << "Route deleted.\n";
}

void addBus() {
    if (routes.empty()) {
        cout << "Age ekta route add korun.\n";
        return;
    }
    Bus b;
    int maxId = 0;
    for (auto& x : buses) maxId = max(maxId, x.id);
    b.id = nextId(maxId);
    b.type = inputStr("Bus type (AC/Non-AC): ");
    b.seats = inputInt("Total seats: ");
    b.driver = inputStr("Driver name: ");
    viewRoutes();
    b.routeId = inputInt("Route ID: ");
    if (findRoute(b.routeId) == -1) {
        cout << "Invalid route ID.\n";
        return;
    }
    b.departure = inputStr("Departure time (e.g. 08:30): ");
    buses.push_back(b);
    saveAll();
    cout << "Bus added. ID = " << b.id << "\n";
}

void viewBuses() {
    if (buses.empty()) {
        cout << "Kono bus nai.\n";
        return;
    }

    vector<Bus> sorted = buses;
    sort(sorted.begin(), sorted.end(),
         [](const Bus& a, const Bus& b) { return a.departure < b.departure; });

    cout << "\nID | Type | Route | Departure | Driver | Seats (available/total)\n";
    cout << "-----------------------------------------------------------------\n";
    for (auto& b : sorted) {
        int ri = findRoute(b.routeId);
        string rn = (ri == -1) ? "N/A" : routes[ri].from + "->" + routes[ri].to;
        cout << b.id << " | " << b.type << " | " << rn << " | " << b.departure << " | "
             << b.driver << " | " << (b.seats - bookedSeats(b.id)) << "/" << b.seats << "\n";
    }
}

void deleteBus() {
    int id = inputInt("Delete korar Bus ID: ");
    int i = findBus(id);
    if (i == -1) {
        cout << "Bus paoa jay nai.\n";
        return;
    }
    buses.erase(buses.begin() + i);

    tickets.erase(remove_if(tickets.begin(), tickets.end(),
                            [id](const Ticket& t) { return t.busId == id; }),
                  tickets.end());
    saveAll();
    cout << "Bus deleted.\n";
}

void searchByDestination() {
    string dest = toLower(inputStr("Destination likhun: "));
    bool found = false;
    for (auto& b : buses) {
        int ri = findRoute(b.routeId);
        if (ri == -1) continue;
        if (toLower(routes[ri].to).find(dest) != string::npos) {
            cout << "Bus " << b.id << " | " << routes[ri].from << "->" << routes[ri].to
                 << " | " << b.departure << " | " << b.type << " | Fare: " << routes[ri].fare
                 << " Tk | Seats left: " << (b.seats - bookedSeats(b.id)) << "\n";
            found = true;
        }
    }
    if (!found) cout << "Kono bus paoa jay nai.\n";
}

void bookTicket() {
    viewBuses();
    int busId = inputInt("\nBus ID select korun: ");
    int bi = findBus(busId);
    if (bi == -1) {
        cout << "Invalid bus.\n";
        return;
    }
    int left = buses[bi].seats - bookedSeats(busId);
    if (left <= 0) {
        cout << "Seat full! Onno bus try korun.\n";
        return;
    }

    cout << "Available seats: ";
    for (int s = 1; s <= buses[bi].seats; s++)
        if (!seatTaken(busId, s)) cout << s << " ";
    cout << "\n";

    int seat = inputInt("Seat no: ");
    if (seat < 1 || seat > buses[bi].seats || seatTaken(busId, seat)) {
        cout << "Seat invalid ba already booked.\n";
        return;
    }

    Ticket t;
    int maxId = 0;
    for (auto& x : tickets) maxId = max(maxId, x.id);
    t.id = nextId(maxId);
    t.busId = busId;
    t.passenger = inputStr("Passenger name: ");
    t.seatNo = seat;
    tickets.push_back(t);
    saveAll();

    int ri = findRoute(buses[bi].routeId);
    cout << "\n===== TICKET =====\n";
    cout << "Ticket ID : " << t.id << "\n";
    cout << "Passenger : " << t.passenger << "\n";
    cout << "Bus       : " << busId << " (" << buses[bi].type << ")\n";
    if (ri != -1) {
        cout << "Route     : " << routes[ri].from << " -> " << routes[ri].to << "\n";
        cout << "Fare      : " << routes[ri].fare << " Tk\n";
    }
    cout << "Seat      : " << seat << "\n";
    cout << "Departure : " << buses[bi].departure << "\n";
    cout << "==================\n";
}

void cancelTicket() {
    int id = inputInt("Cancel korar Ticket ID: ");
    for (size_t i = 0; i < tickets.size(); i++) {
        if (tickets[i].id == id) {
            tickets.erase(tickets.begin() + i);
            saveAll();
            cout << "Ticket cancelled.\n";
            return;
        }
    }
    cout << "Ticket paoa jay nai.\n";
}

void viewTickets() {
    if (tickets.empty()) {
        cout << "Kono ticket nai.\n";
        return;
    }
    cout << "\nTicketID | BusID | Passenger | Seat\n";
    for (auto& t : tickets)
        cout << t.id << " | " << t.busId << " | " << t.passenger << " | " << t.seatNo << "\n";
}

void shortestPath() {
    if (routes.empty()) {
        cout << "Kono route nai.\n";
        return;
    }

    map<string, int> idx;
    vector<string> names;
    for (auto& r : routes) {
        for (const string& s : {r.from, r.to}) {
            if (!idx.count(s)) {
                idx[s] = names.size();
                names.push_back(s);
            }
        }
    }
    int n = names.size();
    vector<vector<pair<int, float>>> adj(n);
    for (auto& r : routes) {
        int a = idx[r.from], b = idx[r.to];
        adj[a].push_back({b, r.distance});
        adj[b].push_back({a, r.distance});
    }

    string s = inputStr("From stop: ");
    string d = inputStr("To stop: ");
    if (!idx.count(s) || !idx.count(d)) {
        cout << "Stop paoa jay nai. (Exact naam likhun)\n";
        return;
    }
    int src = idx[s], dst = idx[d];

    const float INF = 1e9;
    vector<float> dist(n, INF);
    vector<int> prev(n, -1);
    vector<bool> done(n, false);
    dist[src] = 0;

    for (int it = 0; it < n; it++) {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!done[i] && (u == -1 || dist[i] < dist[u])) u = i;
        if (u == -1 || dist[u] == INF) break;
        done[u] = true;
        for (auto& e : adj[u]) {
            if (dist[u] + e.second < dist[e.first]) {
                dist[e.first] = dist[u] + e.second;
                prev[e.first] = u;
            }
        }
    }

    if (dist[dst] == INF) {
        cout << "Duita stop er moddhe kono path nai.\n";
        return;
    }
    vector<int> path;
    for (int v = dst; v != -1; v = prev[v]) path.push_back(v);
    reverse(path.begin(), path.end());

    cout << "Shortest path: ";
    for (size_t i = 0; i < path.size(); i++) {
        cout << names[path[i]];
        if (i + 1 < path.size()) cout << " -> ";
    }
    cout << "\nTotal distance: " << dist[dst] << " km\n";
}

void adminMenu() {
    string pass = inputStr("Admin password: ");
    if (pass != ADMIN_PASS) {
        cout << "Wrong password!\n";
        return;
    }
    int ch;
    do {
        cout << "\n--- ADMIN PANEL ---\n"
             << "1. Add Route\n2. View Routes\n3. Delete Route\n"
             << "4. Add Bus\n5. View Buses\n6. Delete Bus\n"
             << "7. View All Tickets\n0. Back\n";
        ch = inputInt("Choice: ");
        switch (ch) {
            case 1: addRoute(); break;
            case 2: viewRoutes(); break;
            case 3: deleteRoute(); break;
            case 4: addBus(); break;
            case 5: viewBuses(); break;
            case 6: deleteBus(); break;
            case 7: viewTickets(); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
}

void passengerMenu() {
    int ch;
    do {
        cout << "\n--- PASSENGER MENU ---\n"
             << "1. View Buses\n2. Search by Destination\n3. Book Ticket\n"
             << "4. Cancel Ticket\n5. Shortest Route Finder\n0. Back\n";
        ch = inputInt("Choice: ");
        switch (ch) {
            case 1: viewBuses(); break;
            case 2: searchByDestination(); break;
            case 3: bookTicket(); break;
            case 4: cancelTicket(); break;
            case 5: shortestPath(); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
}

int main() {
    loadAll();
    int ch;
    do {
        cout << "\n=====================================\n"
             << "  SMART BUS ROUTE MANAGEMENT SYSTEM\n"
             << "=====================================\n"
             << "1. Admin Login\n2. Passenger\n0. Exit\n";
        ch = inputInt("Choice: ");
        switch (ch) {
            case 1: adminMenu(); break;
            case 2: passengerMenu(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
    saveAll();
    return 0;
}
