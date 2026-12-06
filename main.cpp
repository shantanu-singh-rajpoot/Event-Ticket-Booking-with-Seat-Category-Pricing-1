#include <iostream>
#include <string>
#include <stdexcept>
#include <iomanip>
using namespace std;


// BASE CLASS: TICKET


class Ticket {

protected:
    string category;
    double basePrice;
    double convenienceFee;

    int categoryCapacity;
    int ticketsBooked;

public:

    static int totalTicketsSold;

    Ticket(string cat, double price, double fee, int capacity)
        : category(cat),
          basePrice(price),
          convenienceFee(fee),
          categoryCapacity(capacity),
          ticketsBooked(0) {}

    // Virtual pricing function
    virtual double price() const {
        return basePrice + convenienceFee;
    }

    // Display ticket details
    virtual void display() const {

        cout << left << setw(12) << category
             << " Rs. " << fixed << setprecision(2)
             << price() << endl;
    }

    // Book tickets
    void book(int quantity) {

        if (quantity <= 0) {
            throw invalid_argument(
                "Ticket quantity must be greater than zero!"
            );
        }

        if (ticketsBooked + quantity > categoryCapacity) {
            throw runtime_error(
                "Sorry! This ticket category is sold out."
            );
        }

        ticketsBooked += quantity;
        totalTicketsSold += quantity;
    }

    virtual ~Ticket() {}
};

// Initialize static member
int Ticket::totalTicketsSold = 0;



// REGULAR TICKET


class RegularTicket : public Ticket {

public:

    RegularTicket()
        : Ticket("Regular", 500, 50, 100) {}

    double price() const override {

        return basePrice + convenienceFee;
    }
};



// VIP TICKET


class VIPTicket : public Ticket {

public:

    VIPTicket()
        : Ticket("VIP", 1500, 100, 30) {}

    double price() const override {

        double premiumCharge = basePrice * 0.10;

        return basePrice + premiumCharge + convenienceFee;
    }
};



// STUDENT TICKET


class StudentTicket : public Ticket {

public:

    StudentTicket()
        : Ticket("Student", 300, 20, 70) {}

    double price() const override {

        double discount = basePrice * 0.20;

        return basePrice - discount + convenienceFee;
    }
};



// EVENT CLASS


class Event {

private:

    string eventName;

    const int venueCapacity;

    int totalBooked;
    double totalRevenue;

public:

    Event(string name, int capacity)
        : eventName(name),
          venueCapacity(capacity),
          totalBooked(0),
          totalRevenue(0) {}

    // Ticket booking function
    void bookTicket(Ticket &ticket, int quantity) {

        if (quantity <= 0) {
            throw invalid_argument(
                "Please enter a valid ticket quantity!"
            );
        }

        if (totalBooked + quantity > venueCapacity) {
            throw runtime_error(
                "Venue capacity exceeded! Booking unavailable."
            );
        }

        double totalAmount = ticket.price() * quantity;

        ticket.book(quantity);

        totalBooked += quantity;
        totalRevenue += totalAmount;

        cout << "\n========== BOOKING CONFIRMED ==========\n";

        cout << "Ticket Category: " << quantity
             << " tickets booked" << endl;

        cout << "Price Per Ticket: Rs. "
             << ticket.price() << endl;

        cout << "Total Amount: Rs. "
             << totalAmount << endl;

        cout << "=======================================\n";
    }

    // Event summary
    void displaySummary() const {

        cout << "\n========== EVENT SUMMARY ==========\n";

        cout << "Event Name: " << eventName << endl;

        cout << "Venue Capacity: "
             << venueCapacity << endl;

        cout << "Tickets Sold: "
             << totalBooked << endl;

        cout << "Remaining Seats: "
             << venueCapacity - totalBooked << endl;

        cout << "Total Revenue: Rs. "
             << totalRevenue << endl;

        cout << "Total Tickets Sold: "
             << Ticket::totalTicketsSold << endl;

        cout << "===================================\n";
    }
};



// MAIN FUNCTION


int main() {

    Event event("College Music Fest", 200);

    RegularTicket regular;
    VIPTicket vip;
    StudentTicket student;

    int choice, quantity;

    do {

        cout << "\n====================================\n";
        cout << "       EVENT TICKET BOOKING\n";
        cout << "====================================\n";

        cout << "1. View Ticket Categories\n";
        cout << "2. Book Regular Ticket\n";
        cout << "3. Book VIP Ticket\n";
        cout << "4. Book Student Ticket\n";
        cout << "5. View Event Summary\n";
        cout << "6. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nInvalid input! Enter a number.\n";
            continue;
        }

        try {

            switch (choice) {

                case 1:

                    cout << "\n======= TICKET PRICES =======\n";

                    regular.display();
                    vip.display();
                    student.display();

                    cout << "=============================\n";

                    break;

                case 2:

                    cout << "Enter quantity: ";
                    cin >> quantity;

                    if (cin.fail()) {
                        throw invalid_argument("Invalid quantity!");
                    }

                    event.bookTicket(regular, quantity);

                    break;

                case 3:

                    cout << "Enter quantity: ";
                    cin >> quantity;

                    if (cin.fail()) {
                        throw invalid_argument("Invalid quantity!");
                    }

                    event.bookTicket(vip, quantity);

                    break;

                case 4:

                    cout << "Enter quantity: ";
                    cin >> quantity;

                    if (cin.fail()) {
                        throw invalid_argument("Invalid quantity!");
                    }

                    event.bookTicket(student, quantity);

                    break;

                case 5:

                    event.displaySummary();

                    break;

                case 6:

                    cout << "\nThank you for using our system!\n";

                    break;

                default:

                    cout << "\nInvalid choice! Try again.\n";
            }

        }

        catch (const exception &e) {

            cout << "\nError: " << e.what() << endl;

        }

    } while (choice != 6);

    return 0;
}