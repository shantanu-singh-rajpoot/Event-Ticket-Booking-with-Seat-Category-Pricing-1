#include <iostream>
#include <string>
#include <iomanip>
#include <stdexcept>
#include <limits>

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

    // Static member
    static int totalTicketsSold;

    // Constructor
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

    // Display ticket information
    virtual void display() const {

        cout << left << setw(12) << category
             << "Rs. " << fixed << setprecision(2)
             << price()
             << " | Available: "
             << getAvailableTickets() << endl;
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
                category + " category is sold out or has insufficient tickets!"
            );
        }

        ticketsBooked += quantity;

        totalTicketsSold += quantity;
    }

    // Available tickets
    int getAvailableTickets() const {

        return categoryCapacity - ticketsBooked;
    }

    // Get category name
    string getCategory() const {

        return category;
    }

    // Get booked tickets
    int getTicketsBooked() const {

        return ticketsBooked;
    }

    // Virtual destructor
    virtual ~Ticket() {}
};


// Initialize static member
int Ticket::totalTicketsSold = 0;



// DERIVED CLASS: REGULAR TICKET


class RegularTicket : public Ticket {

public:

    RegularTicket()
        : Ticket("Regular", 500, 50, 100) {}

    // Function overriding
    double price() const override {

        return basePrice + convenienceFee;
    }
};



// DERIVED CLASS: VIP TICKET


class VIPTicket : public Ticket {

public:

    VIPTicket()
        : Ticket("VIP", 1500, 100, 30) {}

    // Function overriding
    double price() const override {

        double premiumCharge = basePrice * 0.10;

        return basePrice + premiumCharge + convenienceFee;
    }
};



// DERIVED CLASS: STUDENT TICKET


class StudentTicket : public Ticket {

public:

    StudentTicket()
        : Ticket("Student", 300, 20, 70) {}

    // Function overriding
    double price() const override {

        double discount = basePrice * 0.20;

        return basePrice - discount + convenienceFee;
    }
};



// EVENT CLASS


class Event {

private:

    string eventName;

    // Constant data member
    const int venueCapacity;

    int totalBooked;

    double totalRevenue;

public:

    // Constructor
    Event(string name, int capacity)
        : eventName(name),
          venueCapacity(capacity),
          totalBooked(0),
          totalRevenue(0) {}

    // Book ticket
    void bookTicket(Ticket &ticket, int quantity) {

        if (quantity <= 0) {

            throw invalid_argument(
                "Please enter a valid ticket quantity!"
            );
        }

        // Check venue capacity
        if (totalBooked + quantity > venueCapacity) {

            throw runtime_error(
                "Venue capacity exceeded! Booking unavailable."
            );
        }

        // Calculate total amount
        double totalAmount = ticket.price() * quantity;

        // Book category tickets
        ticket.book(quantity);

        // Update event records
        totalBooked += quantity;

        totalRevenue += totalAmount;

        // Booking confirmation
        cout << "\n====================================\n";
        cout << "       BOOKING CONFIRMED!\n";
        cout << "====================================\n";

        cout << "Event Name: " << eventName << endl;

        cout << "Ticket Category: "
             << ticket.getCategory() << endl;

        cout << "Quantity: " << quantity << endl;

        cout << "Price Per Ticket: Rs. "
             << ticket.price() << endl;

        cout << "Total Amount: Rs. "
             << totalAmount << endl;

        cout << "Remaining Category Tickets: "
             << ticket.getAvailableTickets() << endl;

        cout << "====================================\n";
    }


    // Display complete ticket availability
    void displayAvailability(
        const Ticket &regular,
        const Ticket &vip,
        const Ticket &student
    ) const {

        cout << "\n========== SEAT AVAILABILITY ==========\n";

        cout << left << setw(15) << "Category"
             << setw(15) << "Available"
             << "Booked" << endl;

        cout << "---------------------------------------\n";

        cout << left << setw(15) << "Regular"
             << setw(15) << regular.getAvailableTickets()
             << regular.getTicketsBooked() << endl;

        cout << left << setw(15) << "VIP"
             << setw(15) << vip.getAvailableTickets()
             << vip.getTicketsBooked() << endl;

        cout << left << setw(15) << "Student"
             << setw(15) << student.getAvailableTickets()
             << student.getTicketsBooked() << endl;

        cout << "---------------------------------------\n";

        cout << "Total Venue Capacity: "
             << venueCapacity << endl;

        cout << "Total Booked: "
             << totalBooked << endl;

        cout << "Remaining Venue Seats: "
             << venueCapacity - totalBooked << endl;

        cout << "=======================================\n";
    }


    // Display revenue and sales summary
    void displaySummary(
        const Ticket &regular,
        const Ticket &vip,
        const Ticket &student
    ) const {

        cout << "\n========== SALES SUMMARY ==========\n";

        cout << "Event Name: "
             << eventName << endl;

        cout << "\nTickets Sold By Category:\n";

        cout << "Regular Tickets: "
             << regular.getTicketsBooked() << endl;

        cout << "VIP Tickets: "
             << vip.getTicketsBooked() << endl;

        cout << "Student Tickets: "
             << student.getTicketsBooked() << endl;

        cout << "\nTotal Tickets Sold: "
             << Ticket::totalTicketsSold << endl;

        cout << "Total Venue Capacity: "
             << venueCapacity << endl;

        cout << "Remaining Seats: "
             << venueCapacity - totalBooked << endl;

        cout << fixed << setprecision(2);

        cout << "\nTotal Revenue: Rs. "
             << totalRevenue << endl;

        cout << "===================================\n";
    }
};



// MAIN FUNCTION


int main() {

    // Create event
    Event event("College Music Fest", 200);

    // Create ticket objects
    RegularTicket regular;
    VIPTicket vip;
    StudentTicket student;

    int choice;
    int quantity;

    do {

        cout << "\n";
        cout << "====================================\n";
        cout << "       EVENT TICKET BOOKING\n";
        cout << "====================================\n";

        cout << "1. View Ticket Categories\n";
        cout << "2. Book Regular Ticket\n";
        cout << "3. Book VIP Ticket\n";
        cout << "4. Book Student Ticket\n";
        cout << "5. View Seat Availability\n";
        cout << "6. View Sales Summary\n";
        cout << "7. Exit\n";

        cout << "\nEnter your choice: ";

        cin >> choice;

        // Input validation
        if (cin.fail()) {

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            cout << "\nInvalid input! Please enter a number.\n";

            continue;
        }

        try {

            switch (choice) {

                // View ticket categories
                case 1:

                    cout << "\n========== TICKET CATEGORIES ==========\n";

                    cout << left << setw(12) << "Category"
                         << "Price Per Ticket | Available\n";

                    cout << "---------------------------------------\n";

                    regular.display();

                    vip.display();

                    student.display();

                    cout << "=======================================\n";

                    break;


                // Book regular ticket
                case 2:

                    cout << "\nEnter number of Regular tickets: ";

                    cin >> quantity;

                    if (cin.fail()) {

                        throw invalid_argument(
                            "Please enter a valid number!"
                        );
                    }

                    event.bookTicket(regular, quantity);

                    break;


                // Book VIP ticket
                case 3:

                    cout << "\nEnter number of VIP tickets: ";

                    cin >> quantity;

                    if (cin.fail()) {

                        throw invalid_argument(
                            "Please enter a valid number!"
                        );
                    }

                    event.bookTicket(vip, quantity);

                    break;


                // Book student ticket
                case 4:

                    cout << "\nEnter number of Student tickets: ";

                    cin >> quantity;

                    if (cin.fail()) {

                        throw invalid_argument(
                            "Please enter a valid number!"
                        );
                    }

                    event.bookTicket(student, quantity);

                    break;


                // Seat availability
                case 5:

                    event.displayAvailability(
                        regular,
                        vip,
                        student
                    );

                    break;


                // Sales summary
                case 6:

                    event.displaySummary(
                        regular,
                        vip,
                        student
                    );

                    break;


                // Exit
                case 7:

                    cout << "\nThank you for using our system!\n";

                    cout << "Have a great event!\n";

                    break;


                default:

                    cout << "\nInvalid choice! Please try again.\n";
            }

        }

        catch (const exception &e) {

            cout << "\nERROR: " << e.what() << endl;

        }

    } while (choice != 7);

    return 0;
}