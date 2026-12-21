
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

// Main Hotel System class
class HotelSystem
{
private:
    RoomManagement roomManagement;

public:

    // Display main menu
    void displayMenu()
    {
        cout << "\n\n====================================";
        cout << "\n   SMART HOTEL BOOKING SYSTEM";
        cout << "\n====================================";

        cout << "\n1. Add Hotel Room";
        cout << "\n2. Display All Rooms";
        cout << "\n3. Display Available Rooms";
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
