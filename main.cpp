#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;


// BASE CLASS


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

    // Virtual function
    virtual double price() const {
        return basePrice + convenienceFee;
    }

    // Display ticket information
    virtual void display() const {
        cout << category << " Ticket: Rs. " << price() << endl;
    }

    // Book tickets
    void book(int quantity) {

        if (quantity <= 0) {
            throw invalid_argument("Invalid ticket quantity!");
        }

        if (ticketsBooked + quantity > categoryCapacity) {
            throw runtime_error("Tickets are sold out!");
        }

        ticketsBooked += quantity;
        totalTicketsSold += quantity;
    }

    int getTicketsBooked() const {
        return ticketsBooked;
    }

    virtual ~Ticket() {}
};

// Static member initialization
int Ticket::totalTicketsSold = 0;



// DERIVED CLASS: REGULAR TICKET


class RegularTicket : public Ticket {

public:
    RegularTicket()
        : Ticket("Regular", 500, 50, 100) {}

    double price() const override {
        return basePrice + convenienceFee;
    }
};



// DERIVED CLASS: VIP TICKET


class VIPTicket : public Ticket {

public:
    VIPTicket()
        : Ticket("VIP", 1500, 100, 30) {}

    double price() const override {
        return basePrice + convenienceFee;
    }
};



// DERIVED CLASS: STUDENT TICKET


class StudentTicket : public Ticket {

public:
    StudentTicket()
        : Ticket("Student", 300, 20, 70) {}

    double price() const override {
        return basePrice + convenienceFee;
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

    void bookTicket(Ticket &ticket, int quantity) {

        if (totalBooked + quantity > venueCapacity) {
            throw runtime_error("Venue capacity exceeded!");
        }

        ticket.book(quantity);

        totalBooked += quantity;
        totalRevenue += ticket.price() * quantity;

        cout << "\nBooking Successful!\n";
        cout << "Category: " << quantity << " tickets booked\n";
        cout << "Total Amount: Rs. "
             << ticket.price() * quantity << endl;
    }

    void displaySummary() const {

        cout << "\n========== EVENT SUMMARY ==========\n";

        cout << "Event Name: " << eventName << endl;
        cout << "Venue Capacity: " << venueCapacity << endl;
        cout << "Tickets Sold: " << totalBooked << endl;
        cout << "Remaining Seats: "
             << venueCapacity - totalBooked << endl;

        cout << "Total Revenue: Rs. "
             << totalRevenue << endl;

        cout << "Total Tickets Sold (Static): "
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

        cout << "\n================================\n";
        cout << "     EVENT TICKET BOOKING\n";
        cout << "================================\n";

        cout << "1. View Ticket Categories\n";
        cout << "2. Book Regular Ticket\n";
        cout << "3. Book VIP Ticket\n";
        cout << "4. Book Student Ticket\n";
        cout << "5. View Event Summary\n";
        cout << "6. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        try {

            switch (choice) {

                case 1:

                    cout << "\n------ TICKET PRICES ------\n";

                    regular.display();
                    vip.display();
                    student.display();

                    break;

                case 2:

                    cout << "Enter quantity: ";
                    cin >> quantity;

                    event.bookTicket(regular, quantity);

                    break;

                case 3:

                    cout << "Enter quantity: ";
                    cin >> quantity;

                    event.bookTicket(vip, quantity);

                    break;

                case 4:

                    cout << "Enter quantity: ";
                    cin >> quantity;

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