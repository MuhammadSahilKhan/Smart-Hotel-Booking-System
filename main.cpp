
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
    bool active;
    Booking* next;
};

// Structure for Hash Table nodes
struct HashNode
{
    int bookingID;
    Booking* booking;
    HashNode* next;
};

struct WaitingCustomer
{
    string customerName;
    string phone;
    int roomNumber;
    WaitingCustomer* next;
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

    // Update room details
    void updateRoom()
    {
        int number;

        cout << "\nEnter Room Number to Update: ";
        cin >> number;

        Room* room = getRoom(number);

        if (room == NULL)
        {
            cout << "\nRoom not found!";
            return;
        }

        if (room->occupied)
        {
            cout << "\nCannot update an occupied room!";
            return;
        }

        string newType;
        double newPrice;

        cout << "Enter New Room Type: ";
        cin >> newType;

        cout << "Enter New Room Price: ";
        cin >> newPrice;

        if (newPrice <= 0)
        {
            cout << "\nInvalid price!";
            return;
        }

        room->roomType = newType;
        room->price = newPrice;

        cout << "\nRoom details updated successfully!";
    }

    // Delete a hotel room
    void deleteRoom()
    {
        int number;

        cout << "\nEnter Room Number to Delete: ";
        cin >> number;

        int index = -1;

        // Find room index
        for (int i = 0; i < count; i++)
        {
            if (rooms[i].roomNumber == number)
            {
                index = i;
                break;
            }
        }

        if (index == -1)
        {
            cout << "\nRoom not found!";
            return;
        }

        if (rooms[index].occupied)
        {
            cout << "\nCannot delete an occupied room!";
            return;
        }

        // Shift remaining rooms to the left
        for (int i = index; i < count - 1; i++)
        {
            rooms[i] = rooms[i + 1];
        }

        count--;

        cout << "\nRoom deleted successfully!";
    }

};

// Class to manage bookings using Singly Linked List
class BookingManagement
{
private:
    Booking* head;
    int nextBookingID;

    int tableSize;
    int bookingCount;
    HashNode** hashTable;

    // Hash function to calculate index
    int hashFunction(int id)
    {
        return id % tableSize;
    }

    // Insert booking into Hash Table
    void insertHash(Booking* booking)
    {
        // Check load factor before insertion
        if ((double)(bookingCount + 1) / tableSize > 0.75)
        {
            resizeHashTable();
        }

        int index = hashFunction(booking->bookingID);

        HashNode* newNode = new HashNode;

        newNode->bookingID = booking->bookingID;
        newNode->booking = booking;

        newNode->next = hashTable[index];
        hashTable[index] = newNode;

        bookingCount++;
    }

    // Search booking in Hash Table
    Booking* searchHash(int id)
    {
        int index = hashFunction(id);

        HashNode* current = hashTable[index];

        while (current != NULL)
        {
            if (current->bookingID == id)
            {
                return current->booking;
            }

            current = current->next;
        }

        return NULL;
    }

    void resizeHashTable()
    {
        int oldSize = tableSize;
        HashNode** oldTable = hashTable;

        tableSize = tableSize * 2;

        hashTable = new HashNode*[tableSize];

        for (int i = 0; i < tableSize; i++)
            hashTable[i] = NULL;

        // Move existing nodes into the new table
        for (int i = 0; i < oldSize; i++)
        {
            HashNode* current = oldTable[i];

            while (current != NULL)
            {
                HashNode* nextNode = current->next;

                int index = hashFunction(current->bookingID);

                current->next = hashTable[index];
                hashTable[index] = current;

                current = nextNode;
            }
        }

        delete[] oldTable;
    }

public:

    // Constructor
    BookingManagement()
    {
        head = NULL;
        nextBookingID = 1001;

        tableSize = 100;
        bookingCount = 0;

        hashTable = new HashNode*[tableSize];

        for (int i = 0; i < tableSize; i++)
            hashTable[i] = NULL;
    }

    // Destructor
    ~BookingManagement()
    {
        // Delete Booking Linked List
        Booking* current = head;

        while (current != NULL)
        {
            Booking* temp = current;
            current = current->next;
            delete temp;
        }

        // Delete Hash Table nodes
        for (int i = 0; i < tableSize; i++)
        {
            HashNode* currentHash = hashTable[i];

            while (currentHash != NULL)
            {
                HashNode* temp = currentHash;
                currentHash = currentHash->next;
                delete temp;
            }
        }

        // Delete dynamic Hash Table array
        delete[] hashTable;
    }

    // Add a new booking
    void addBooking(string name, string phone, int roomNumber)
    {
        Booking* newBooking = new Booking;

        newBooking->bookingID = nextBookingID;
        newBooking->customerName = name;
        newBooking->phone = phone;
        newBooking->roomNumber = roomNumber;
        newBooking->active = true;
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

        insertHash(newBooking);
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
            if (current->active)
                cout << "\nStatus: Active";
            else
                cout << "\nStatus: Cancelled";

            cout << "\n--------------------------------";

            current = current->next;
        }
    }

    // Search booking using Hash Table
    void searchBooking(int id)
    {
        Booking* found = searchHash(id);

        if (found != NULL)
        {
            cout << "\nBooking Found!";
            cout << "\nBooking ID: " << found->bookingID;
            cout << "\nCustomer Name: " << found->customerName;
            cout << "\nPhone: " << found->phone;
            cout << "\nRoom Number: " << found->roomNumber;

            if (found->active)
                cout << "\nStatus: Active";
            else
                cout << "\nStatus: Cancelled";
        }
        else
        {
            cout << "\nBooking not found!";
        }
    }

    // Display booking history of a customer
    void displayCustomerHistory(string name)
    {
        Booking* current = head;
        bool found = false;

        while (current != NULL)
        {
            if (current->customerName == name)
            {
                cout << "\nBooking ID: " << current->bookingID;
                cout << "\nCustomer Name: " << current->customerName;
                cout << "\nPhone: " << current->phone;
                cout << "\nRoom Number: " << current->roomNumber;
                if (current->active)
                    cout << "\nStatus: Active";
                else
                    cout << "\nStatus: Cancelled";

                cout << "\n--------------------------";

                found = true;
            }

            current = current->next;
        }

        if (found == false)
        {
            cout << "\nNo booking history found for this customer!";
        }
    }
    // Cancel booking using Booking ID
    int cancelBooking(int id)
    {
        Booking* current = head;

        while (current != NULL)
        {
            if (current->bookingID == id && current->active == true)
            {
                current->active = false;

                cout << "\nBooking cancelled successfully!";

                return current->roomNumber;
            }

            current = current->next;
        }

        cout << "\nBooking not found!";
        return -1;
    }

};

class WaitingList
{
private:
    WaitingCustomer* front;
    WaitingCustomer* rear;

public:
    WaitingList()
    {
        front = NULL;
        rear = NULL;
    }

    // Destructor
    ~WaitingList()
    {
        while (front != NULL)
        {
            WaitingCustomer* temp = front;
            front = front->next;
            delete temp;
        }

        rear = NULL;
    }

    // Add customer to waiting list
    void enqueue(string name, string phone, int roomNumber)
    {
        WaitingCustomer* newCustomer = new WaitingCustomer;

        newCustomer->customerName = name;
        newCustomer->phone = phone;
        newCustomer->roomNumber = roomNumber;
        newCustomer->next = NULL;

        if (front == NULL)
        {
            front = newCustomer;
            rear = newCustomer;
        }
        else
        {
            rear->next = newCustomer;
            rear = newCustomer;
        }

        cout << "\nCustomer added to waiting list!";
    }

    // Remove first customer from waiting list
    WaitingCustomer* dequeue()
    {
        if (front == NULL)
        {
            return NULL;
        }

        WaitingCustomer* temp = front;

        front = front->next;

        if (front == NULL)
        {
            rear = NULL;
        }

        return temp;
    }

    // Get the first customer in the waiting list
    WaitingCustomer* getFront()
    {
        return front;
    }

    // Remove a specific customer from the waiting list
    void removeCustomer(WaitingCustomer* previous, WaitingCustomer* customer)
    {
        if (previous == NULL)
        {
            dequeue();
        }
        else
        {
            previous->next = customer->next;

            if (customer == rear)
            {
                rear = previous;
            }
        }

        delete customer;
    }

    // Display all customers in waiting list
    void displayWaitingList()
    {
        if (front == NULL)
        {
            cout << "\nWaiting list is empty!";
            return;
        }

        WaitingCustomer* current = front;

        cout << "\n========== WAITING LIST ==========\n";

        while (current != NULL)
        {
            cout << "\nCustomer Name: " << current->customerName;
            cout << "\nPhone: " << current->phone;
            cout << "\nRequested Room: " << current->roomNumber;
            cout << "\n--------------------------------";

            current = current->next;
        }
    }
};

// Main Hotel System class
class HotelSystem
{
private:
    RoomManagement roomManagement;
    BookingManagement bookingManagement;
    WaitingList waitingList;

public: 
    // Book a hotel room
    void bookRoom()
    {
        string name, phone;
        int roomNumber;

        cout << "\nEnter Customer Name: ";
        cin >> name;

        // Validate customer name
        if (name.length() < 3)
        {
            cout << "\nName must contain at least 3 characters!";
            return;
        }

        for (int i = 0; i < name.length(); i++)
        {
            if (!((name[i] >= 'A' && name[i] <= 'Z') ||
                (name[i] >= 'a' && name[i] <= 'z')))
            {
                cout << "\nName must contain letters only!";
                return;
            }
        }

        cout << "Enter Phone Number: ";
        cin >> phone;

        // Validate phone number
        if (phone.length() != 11)
        {
            cout << "\nPhone number must contain 11 digits!";
            return;
        }

        for (int i = 0; i < phone.length(); i++)
        {
            if (phone[i] < '0' || phone[i] > '9')
            {
                cout << "\nPhone number must contain digits only!";
                return;
            }
        }

        cout << "Enter Room Number: ";
        cin >> roomNumber;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "\nRoom number must contain digits only!";
            return;
        }

        if (roomNumber <= 0)
        {
            cout << "\nInvalid room number!";
            return;
        }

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
            char choice;

            cout << "\nRoom is already occupied!";
            cout << "\nDo you want to join the waiting list? (y/n): ";
            cin >> choice;

            if (choice == 'y' || choice == 'Y')
            {
                waitingList.enqueue(name, phone, roomNumber);
            }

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

                // Check the entire waiting list
                WaitingCustomer* previous = NULL;
                WaitingCustomer* customer = waitingList.getFront();

                while (customer != NULL)
                {
                    if (customer->roomNumber == roomNumber)
                    {
                        // Book the available room
                        bookingManagement.addBooking(
                            customer->customerName,
                            customer->phone,
                            roomNumber
                        );

                        // Remove customer from waiting list
                        waitingList.removeCustomer(previous, customer);

                        room->occupied = true;

                        cout << "\nRoom automatically assigned to waiting customer!";

                        break;
                    }

                    previous = customer;
                    customer = customer->next;
                }
            }
        }
    }

    // Display customer booking history
    void customerHistory()
    {
        string name;

        cout << "\nEnter Customer Name: ";
        cin >> name;

        bookingManagement.displayCustomerHistory(name);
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
        cout << "\n8. Display Waiting List";
        cout << "\n9. Customer Booking History";
        cout << "\n10. Update Room Details";
        cout << "\n11. Delete Hotel Room";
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

                case 8:
                    waitingList.displayWaitingList();
                    break;

                case 9:
                    customerHistory();
                    break;

                    case 10:
                        roomManagement.updateRoom();
                        break;

                case 11:
                    roomManagement.deleteRoom();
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