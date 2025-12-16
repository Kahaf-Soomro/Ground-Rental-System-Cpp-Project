#include<iostream>
#include<string>
#include<vector>
using namespace std;

class Ground {
protected:
    string groundName;
    string groundType;
    double rentPerHour;
public:
    Ground(string name, string type, double rent) {
        groundName = name;
        groundType = type;
        rentPerHour = rent;
    }

    virtual void displayDetails() {
        cout << "\nGround Name: " << groundName;
        cout << "\nGround Type: " << groundType;
        cout << "\nRent per hour: " << rentPerHour << endl;
    }

    virtual double calculateRent(int hours) {
        return rentPerHour * hours;
    }

    string getName() const {
        return groundName;
    }

    virtual ~Ground() {}
};

class CricketGround : public Ground {
    int pitchCount;
public:
    CricketGround(string name, double rent, int pitches) : Ground(name, "Cricket", rent) {
        pitchCount = pitches;
    }

    void displayDetails() override {
        Ground::displayDetails();
        cout << "Pitch Count: " << pitchCount << endl;
    }
};

class FootballGround : public Ground {
    bool hasFloodLights;
public:
    FootballGround(string name, double rent, bool lights) : Ground(name, "Football", rent) {
        hasFloodLights = lights;
    }

    void displayDetails() override {
        Ground::displayDetails();
        cout << "Flood Lights: " << (hasFloodLights ? "Yes" : "No") << endl;
    }
};

class Booking {
    string customerName;
    Ground* bookedGround;
    int hoursBooked;
    double totalAmount;
public:
    Booking(string name, Ground* ground, int hours) {
        customerName = name;
        bookedGround = ground;
        hoursBooked = hours;
        totalAmount = bookedGround->calculateRent(hoursBooked);
    }

    void displayBooking() {
        cout << "\n--- Booking Details ---\n";
        cout << "Customer Name: " << customerName << endl;
        cout << "Ground Booked: " << bookedGround->getName() << endl;
        cout << "Hours Booked: " << hoursBooked << endl;
        cout << "Total Rent: " << totalAmount << endl;
    }

    double getAmount() const {
        return totalAmount;
    }
};

class GroundRentalSystem {
    vector<Ground*> grounds;
    vector<Booking> bookings;
public:
    GroundRentalSystem() {
        grounds.push_back(new CricketGround("Wapda cricket ground", 1200, 2));
        grounds.push_back(new CricketGround("Kotri Cricket Ground", 1000, 1));
        grounds.push_back(new FootballGround("Rani bhaag Football Park", 1500, true));
        grounds.push_back(new FootballGround("Boulevard indoor soccer ground ", 1100, false));
    }

    void showAllGrounds() {
        cout << "\n--- Available Grounds ---\n";
        for (int i = 0; i < grounds.size(); i++) {
            cout << "\n[" << i + 1 << "]";
            grounds[i]->displayDetails();
        }
    }

    void makeBooking() {
        string name;
        int choice, hours;
        showAllGrounds();
        cout << "\nEnter your name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter ground number to book: ";
        cin >> choice;
        if (choice < 1 || choice > grounds.size()) {
            cout << "Invalid choice\n";
            return;
        }
        cout << "Enter hours you want to book: ";
        cin >> hours;
        bookings.push_back(Booking(name, grounds[choice - 1], hours));
        cout << "\nBooking Successful!\n";
    }

    void showAllBookings() {
        if (bookings.empty()) {
            cout << "\nNo bookings yet!\n";
            return;
        }
        for (int i = 0; i < bookings.size(); i++) {
            bookings[i].displayBooking();
        }
    }

    void totalEarnings() {
        double total = 0;
        for (auto& b : bookings)
            total += b.getAmount();
        cout << "\nTotal Earnings: " << total << endl;
    }

    ~GroundRentalSystem() {
        for (auto g : grounds)
            delete g;
    }
};

int main() {
    GroundRentalSystem system;
    int choice;
    while (true) {
        cout << "\n===== Ground Rental System =====\n";
        cout << "1. Show all grounds\n";
        cout << "2. Make a booking\n";
        cout << "3. Show all bookings\n";
        cout << "4. Show total earnings\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                system.showAllGrounds();
                break;
            case 2:
                system.makeBooking();
                break;
            case 3:
                system.showAllBookings();
                break;
            case 4:
                system.totalEarnings();
                break;
            case 5:
                cout << "Exiting System...\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }
}
