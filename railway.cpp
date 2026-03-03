#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Ticket {
    int ticketNumber;
    string name;
    int age;
    string source;
    string destination;
    string travelClass;
    int seats;
    double totalFare;
};

Ticket tickets[100];
int ticketCount = 0;

// Distance Function
int getDistance(string source, string destination) {

    if ((source == "Chennai" && destination == "Bangalore") ||
        (source == "Bangalore" && destination == "Chennai"))
        return 350;

    else if ((source == "Chennai" && destination == "Hyderabad") ||
             (source == "Hyderabad" && destination == "Chennai"))
        return 630;

    else if ((source == "Bangalore" && destination == "Hyderabad") ||
             (source == "Hyderabad" && destination == "Bangalore"))
        return 570;

    else if ((source == "Chennai" && destination == "Mumbai") ||
             (source == "Mumbai" && destination == "Chennai"))
        return 1330;

    else
        return -1;
}

// Book Ticket
void bookTicket() {

    if (ticketCount >= 100) {
        cout << "\nNo more tickets can be booked!\n";
        return;
    }

    Ticket t;

    t.ticketNumber = rand() % 90000000 + 10000000;

    cout << "\nEnter Passenger Name: ";
    cin.ignore();
    getline(cin, t.name);

    cout << "Enter Age: ";
    cin >> t.age;

    cout << "Enter Source (Chennai/Bangalore/Hyderabad/Mumbai): ";
    cin.ignore();
    getline(cin, t.source);

    cout << "Enter Destination: ";
    getline(cin, t.destination);

    int distance = getDistance(t.source, t.destination);

    if (distance == -1) {
        cout << "\nInvalid Route!\n";
        return;
    }

    cout << "\nSelect Class:\n";
    cout << "1. General (1 per km)\n";
    cout << "2. Sleeper (2 per km)\n";
    cout << "3. AC (4 per km)\n";
    cout << "Enter choice: ";

    int classChoice;
    cin >> classChoice;

    double ratePerKm;

    if (classChoice == 1) {
        ratePerKm = 1;
        t.travelClass = "General";
    }
    else if (classChoice == 2) {
        ratePerKm = 2;
        t.travelClass = "Sleeper";
    }
    else if (classChoice == 3) {
        ratePerKm = 4;
        t.travelClass = "AC";
    }
    else {
        cout << "\nInvalid Class!\n";
        return;
    }

    cout << "Enter Number of Seats: ";
    cin >> t.seats;

    t.totalFare = distance * ratePerKm * t.seats;

    tickets[ticketCount] = t;
    ticketCount++;

    cout << "\n✅ Ticket Booked Successfully!\n";
    cout << "Ticket Number: " << t.ticketNumber << endl;
    cout << "Total Fare: " << t.totalFare << endl;
}

// View Ticket by Ticket Number
void viewTicket() {

    int number;
    cout << "\nEnter Ticket Number: ";
    cin >> number;

    for (int i = 0; i < ticketCount; i++) {
        if (tickets[i].ticketNumber == number) {

            cout << "\n----- Ticket Details -----\n";
            cout << "Name: " << tickets[i].name << endl;
            cout << "Age: " << tickets[i].age << endl;
            cout << "From: " << tickets[i].source << endl;
            cout << "To: " << tickets[i].destination << endl;
            cout << "Class: " << tickets[i].travelClass << endl;
            cout << "Seats: " << tickets[i].seats << endl;
            cout << "Total Fare: " << tickets[i].totalFare << endl;
            return;
        }
    }

    cout << "\nTicket Not Found!\n";
}

// Cancel Ticket
void cancelTicket() {

    int number;
    cout << "\nEnter Ticket Number to Cancel: ";
    cin >> number;

    for (int i = 0; i < ticketCount; i++) {

        if (tickets[i].ticketNumber == number) {

            for (int j = i; j < ticketCount - 1; j++) {
                tickets[j] = tickets[j + 1];
            }

            ticketCount--;
            cout << "\nTicket Cancelled Successfully!\n";
            return;
        }
    }

    cout << "\nTicket Not Found!\n";
}

// Show Total Tickets
void showTotalTickets() {
    cout << "\nTotal Tickets Booked: " << ticketCount << endl;
}

int main() {

    srand(time(0));
    int choice;

    do {
        cout << "\n========== Railway Reservation System ==========\n";
        cout << "1. Book Ticket\n";
        cout << "2. View Ticket\n";
        cout << "3. Cancel Ticket\n";
        cout << "4. Show Total Tickets\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: bookTicket(); break;
            case 2: viewTicket(); break;
            case 3: cancelTicket(); break;
            case 4: showTotalTickets(); break;
            case 5: cout << "\nThank You!\n"; break;
            default: cout << "\nInvalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}