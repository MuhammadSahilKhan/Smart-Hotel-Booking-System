
#include <iostream>
#include <string>
using namespace std;

// Structure to store hotel room information
struct Room
{
    int roomNumber;
    string roomType;
    double price;
    bool occupied;
};

// Structure to store customer booking information
struct Booking
{
    int bookingID;
    string customerName;
    string phone;
    int roomNumber;
    string status;
};

// Main Hotel System class
class HotelSystem
{
public:

    // Display the main menu
    void displayMenu()
    {
        cout << "\n====================================";
        cout << "\n   SMART HOTEL BOOKING SYSTEM";
        cout << "\n====================================";

        cout << "\n1. Add Hotel Room";
        cout << "\n2. Display All Rooms";
        cout << "\n3. Display Available Rooms";
        cout << "\n4. Book a Room";
        cout << "\n5. Search Booking";
        cout << "\n6. Cancel Reservation";
        cout << "\n7. Customer Booking History";
        cout << "\n8. Display Waiting List";
        cout << "\n9. Save Data";
        cout << "\n0. Exit";

        cout << "\n====================================";
    }

    // Run the hotel system
    void run()
    {
        int choice;

        do
        {
            displayMenu();

            cout << "\nEnter your choice: ";
            cin >> choice;

            switch (choice)
            {
                case 1:
                    cout << "\nAdd Room feature will be implemented.";
                    break;

                case 2:
                    cout << "\nDisplay All Rooms feature will be implemented.";
                    break;

                case 3:
                    cout << "\nAvailable Rooms feature will be implemented.";
                    break;

                case 4:
                    cout << "\nRoom Booking feature will be implemented.";
                    break;

                case 5:
                    cout << "\nSearch Booking feature will be implemented.";
                    break;

                case 6:
                    cout << "\nCancel Reservation feature will be implemented.";
                    break;

                case 7:
                    cout << "\nCustomer History feature will be implemented.";
                    break;

                case 8:
                    cout << "\nWaiting List feature will be implemented.";
                    break;

                case 9:
                    cout << "\nFile Handling feature will be implemented.";
                    break;

                case 0:
                    cout << "\nThank you for using our system!";
                    break;

                default:
                    cout << "\nInvalid choice! Please try again.";
            }

            cout << endl;

        } while (choice != 0);
    }
};

// Main function
int main()
{
    HotelSystem hotel;

    hotel.run();

    return 0;
}
