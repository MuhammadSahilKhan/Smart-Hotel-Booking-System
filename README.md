# Smart Hotel Room Booking & Allocation System

A C++ based Data Structures semester project that manages hotel rooms, customer bookings, reservations, and waiting lists using different data structures.

## Project Overview

The Smart Hotel Room Booking & Allocation System is designed to make hotel room management easier and more efficient. It allows users to manage rooms, book reservations, search bookings, cancel reservations, and automatically assign available rooms to customers on the waiting list.

The project also compares the performance of different data structures using 50,000 records.

## Features

- Add and manage hotel rooms.
- Display all rooms and available rooms.
- Book rooms for customers.
- Search bookings using Booking ID.
- Cancel reservations.
- Maintain a waiting list when rooms are occupied.
- Automatically assign available rooms to waiting customers.
- Display customer booking history.
- Update room details.
- Delete hotel rooms.
- Validate customer information and booking inputs.
- Compare data structure performance.

## Data Structures Used

| Data Structure | Purpose |
|---|---|
| Dynamic Array | Store and manage hotel rooms |
| Singly Linked List | Store booking records |
| Hash Table (Separate Chaining) | Search bookings using Booking ID |
| Queue (Linked List) | Manage customers waiting for rooms |

## Technologies Used

- Programming Language: C++
- Compiler: MinGW GCC
- IDE: Visual Studio Code
- Version Control: Git and GitHub

## Project Structure

```text
Smart-Hotel-Booking-System/
│
├── main.cpp
├── benchmark.cpp
├── .gitignore
└── README.md
```

## How to Run the Project

### 1. Clone the Repository

```bash
git clone https://github.com/MuhammadSahilKhan/Smart-Hotel-Booking-System.git
```

### 2. Open the Project Folder

```bash
cd Smart-Hotel-Booking-System
```

### 3. Compile the Main Program

```bash
g++ -std=c++11 main.cpp -o hotel.exe
```

### 4. Run the Program

```bash
./hotel.exe
```

## Performance Benchmarking

The project includes a separate `benchmark.cpp` program to compare the performance of three data structures:

- Dynamic Array
- Singly Linked List
- Hash Table

The benchmark uses 50,000 records and measures insertion and search execution time.

### Run Benchmark

```bash
g++ -std=c++11 benchmark.cpp -o benchmark.exe
```

```bash
./benchmark.exe
```

**Note:** The benchmark uses a simplified Hash Table implementation for comparison. It is separate from the main program's Hash Table implementation, which uses Separate Chaining.

## Git and Version Control

Git and GitHub are used to manage the project development.

The project uses:
- Main branch for the stable version.
- Develop branch for integration.
- Feature branches for individual features.

## Project Purpose

This project demonstrates the practical implementation and comparison of fundamental data structures through a real-world hotel booking management system.

## Author

**Muhammad Sahil Khan**

BS Artificial Intelligence Student  
Institute of Space Technology (IST), Islamabad

## License

This project is developed for academic and educational purposes.
