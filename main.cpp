
#include <iostream>
#include <string>
using namespace std;

// Structure to store room information
struct Room
{
    int roomNumber;
    string roomType;
    double price;
    bool occupied;
};

// Structure to store booking information
struct Booking
{
    int bookingID;
    string customerName;
    string phone;
    int roomNumber;
    Booking* next;
};

// Class to manage hotel rooms using Dynamic Array
class RoomManagement
{
private:
    Room* rooms;
    int capacity;
    int count;

    // Increase array capacity when it becomes full
    void resize()
    {
        capacity = capacity * 2;

        Room* newRooms = new Room[capacity];

        for (int i = 0; i < count; i++)
        {
            newRooms[i] = rooms[i];
        }

        delete[] rooms;
        rooms = newRooms;
    }

public:

    // Constructor
    RoomManagement()
    {
        capacity = 5;
        count = 0;
        rooms = new Room[capacity];
    }

    // Destructor
    ~RoomManagement()
    {
        delete[] rooms;
    }

    // Search for a room by room number
    bool searchRoom(int number)
    {
        for (int i = 0; i < count; i++)
        {
            if (rooms[i].roomNumber == number)
            {
                return true;
            }
        }

        return false;
    }

    // Get room information using room number
    Room* getRoom(int number)
    {
        for (int i = 0; i < count; i++)
        {
            if (rooms[i].roomNumber == number)
            {
                return &rooms[i];
            }
        }

        return NULL;
    }

    // Add a new hotel room
    void addRoom()
    {
        Room newRoom;

        cout << "\nEnter Room Number: ";
        cin >> newRoom.roomNumber;

        // Check duplicate room number
        if (searchRoom(newRoom.roomNumber))
        {
            cout << "\nRoom already exists!";
            return;
        }

        cout << "Enter Room Type: ";
        cin >> newRoom.roomType;

        cout << "Enter Room Price: ";
        cin >> newRoom.price;

        if (newRoom.price <= 0)
        {
            cout << "\nInvalid room price!";
            return;
        }

        newRoom.occupied = false;

        // Resize array if full
        if (count == capacity)
        {
            resize();
        }

        rooms[count] = newRoom;
        count++;

        cout << "\nRoom added successfully!";
    }

    // Display all hotel rooms
    void displayAllRooms()
    {
        if (count == 0)
        {
            cout << "\nNo rooms available!";
            return;
        }

        cout << "\n========== ALL HOTEL ROOMS ==========\n";

        for (int i = 0; i < count; i++)
        {
            cout << "\nRoom Number: " << rooms[i].roomNumber;
            cout << "\nRoom Type: " << rooms[i].roomType;
            cout << "\nPrice: " << rooms[i].price;

            if (rooms[i].occupied)
                cout << "\nStatus: Occupied";
            else
                cout << "\nStatus: Available";

            cout << "\n--------------------------------";
        }
    }

    // Display only available rooms
    void displayAvailableRooms()
    {
        bool found = false;

        cout << "\n========== AVAILABLE ROOMS ==========\n";

        for (int i = 0; i < count; i++)
        {
            if (!rooms[i].occupied)
            {
                cout << "\nRoom Number: " << rooms[i].roomNumber;
                cout << "\nRoom Type: " << rooms[i].roomType;
                cout << "\nPrice: " << rooms[i].price;
                cout << "\n--------------------------------";

                found = true;
            }
        }

        if (!found)
        {
            cout << "\nNo available rooms!";
        }
    }
};

// Class to manage bookings using Singly Linked List
class BookingManagement
{
private:
    Booking* head;
    int nextBookingID;

public:

    // Constructor
    BookingManagement()
    {
        head = NULL;
        nextBookingID = 1001;
    }

    // Destructor
    ~BookingManagement()
    {
        Booking* current = head;

        while (current != NULL)
        {
            Booking* temp = current;
            current = current->next;
            delete temp;
        }
    }

    // Add a new booking
    void addBooking(string name, string phone, int roomNumber)
    {
        Booking* newBooking = new Booking;

        newBooking->bookingID = nextBookingID;
        newBooking->customerName = name;
        newBooking->phone = phone;
        newBooking->roomNumber = roomNumber;
        newBooking->next = NULL;

        if (head == NULL)
        {
            head = newBooking;
        }
        else
        {
            Booking* current = head;

            while (current->next != NULL)
            {
                current = current->next;
            }

            current->next = newBooking;
        }

        cout << "\nBooking successful!";
        cout << "\nYour Booking ID is: " << nextBookingID;

        nextBookingID++;
    }

    // Display all bookings
    void displayBookings()
    {
        if (head == NULL)
        {
            cout << "\nNo bookings found!";
            return;
        }

        Booking* current = head;

        cout << "\n========== ALL BOOKINGS ==========\n";

        while (current != NULL)
        {
            cout << "\nBooking ID: " << current->bookingID;
            cout << "\nCustomer Name: " << current->customerName;
            cout << "\nPhone: " << current->phone;
            cout << "\nRoom Number: " << current->roomNumber;
            cout << "\n--------------------------------";

            current = current->next;
        }
    }

    // Search booking using Booking ID
    void searchBooking(int id)
    {
        Booking* current = head;

        while (current != NULL)
        {
            if (current->bookingID == id)
            {
                cout << "\nBooking Found!";
                cout << "\nBooking ID: " << current->bookingID;
                cout << "\nCustomer Name: " << current->customerName;
                cout << "\nPhone: " << current->phone;
                cout << "\nRoom Number: " << current->roomNumber;

                return;
            }

            current = current->next;
        }

        cout << "\nBooking not found!";
    }

    // Cancel booking using Booking ID
    int cancelBooking(int id)
    {
        Booking* current = head;
        Booking* previous = NULL;

        while (current != NULL)
        {
            if (current->bookingID == id)
            {
                int roomNumber = current->roomNumber;

                if (previous == NULL)
                {
                    head = current->next;
                }
                else
                {
                    previous->next = current->next;
                }

                delete current;

                cout << "\nBooking cancelled successfully!";
                return roomNumber;
            }

            previous = current;
            current = current->next;
        }

        cout << "\nBooking not found!";
        return -1;
    }
};


// Main Hotel System class
class HotelSystem
{
private:
    RoomManagement roomManagement;
    BookingManagement bookingManagement;

public:

    // Book a hotel room
    void bookRoom()
    {
        string name, phone;
        int roomNumber;

        cout << "\nEnter Customer Name: ";
        cin >> name;

        cout << "Enter Phone Number: ";
        cin >> phone;

        cout << "Enter Room Number: ";
        cin >> roomNumber;

        // Get room information
        Room* room = roomManagement.getRoom(roomNumber);

        if (room == NULL)
        {
            cout << "\nRoom does not exist!";
            return;
        }

        // Check room availability
        if (room->occupied)
        {
            cout << "\nRoom is already occupied!";
            return;
        }

        room->occupied = true;

        bookingManagement.addBooking(name, phone, roomNumber);
    }

    // Cancel a hotel booking
    void cancelReservation()
    {
        int id;

        cout << "\nEnter Booking ID to cancel: ";
        cin >> id;

        int roomNumber = bookingManagement.cancelBooking(id);

        if (roomNumber != -1)
        {
            Room* room = roomManagement.getRoom(roomNumber);

            if (room != NULL)
            {
                room->occupied = false;

                cout << "\nRoom " << roomNumber << " is now available!";
            }
        }
    }

    // Display main menu
    void displayMenu()
    {
        cout << "\n\n====================================";
        cout << "\n   SMART HOTEL BOOKING SYSTEM";
        cout << "\n====================================";

        cout << "\n1. Add Hotel Room";
        cout << "\n2. Display All Rooms";
        cout << "\n3. Display Available Rooms";
        cout << "\n4. Book a Room";
        cout << "\n5. Display All Bookings";
        cout << "\n6. Search Booking by ID";
        cout << "\n7. Cancel Booking";
        cout << "\n0. Exit";

        cout << "\n====================================";
    }

    // Run hotel system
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
                    roomManagement.addRoom();
                    break;

                case 2:
                    roomManagement.displayAllRooms();
                    break;

                case 3:
                    roomManagement.displayAvailableRooms();
                    break;

                case 4:
                    bookRoom();
                    break;

                case 5:
                    bookingManagement.displayBookings();
                    break;

                case 6:
                    {
                        int id;

                        cout << "\nEnter Booking ID: ";
                        cin >> id;

                        bookingManagement.searchBooking(id);
                        break;
                    }
                case 7:
                    cancelReservation();
                    break;
                
                case 0:
                    cout << "\nThank you for using the system!";
                    break;

                default:
                    cout << "\nInvalid choice!";
            }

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