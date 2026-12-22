# Smart Hotel Room Booking & Allocation System

A C++11 Data Structures project for managing hotel rooms, bookings, and waiting customers.

## Main application

`main.cpp` contains the interactive hotel system:
- Dynamic array for room records
- Singly linked list for booking records
- Separate-chaining hash table for booking-ID lookup
- Linked queue for customers waiting for an occupied room
- Room addition, display, update, deletion, booking, search, cancellation, and customer history
- Automatic assignment to a waiting customer when their requested room becomes available

Compile and run:

```bash
g++ -std=c++11 -O2 main.cpp -o hotel
./hotel
```

On Windows MinGW:

```bash
g++ -std=c++11 -O2 main.cpp -o hotel.exe
hotel.exe
```

## Benchmark program

`benchmark.cpp` compares three implementations of the same booking-ID storage/search problem:
1. Dynamic array
2. Singly linked list
3. Hash table using separate chaining

It tests 10,000, 25,000, 50,000, and 100,000 records. For each structure and dataset size it measures insertion, 1,000 searches distributed across existing booking IDs, and a 10,000-operation mixed workload (search, insert, search, delete). All structures receive the same generated IDs and operation pattern.

Compile and run:

```bash
g++ -std=c++11 -O2 benchmark.cpp -o benchmark
./benchmark
```

On Windows MinGW:

```bash
g++ -std=c++11 -O2 benchmark.cpp -o benchmark.exe
benchmark.exe
```

The program creates `benchmark_results.csv` in its current working directory.

## Generate performance graphs

Install Matplotlib if required:

```bash
python -m pip install matplotlib
```

Then, from the same folder as the CSV:

```bash
python plot_results.py
```

This creates four PNG graphs: insertion time, search time, mixed-operation time, and estimated data-structure memory.

## Complexity analysis

| Operation | Dynamic Array | Singly Linked List | Separate-Chaining Hash Table |
|---|---:|---:|---:|
| Append/insert | Amortized O(1) | O(1) with tail pointer | Average O(1), worst O(n) |
| Search by booking ID | O(n) | O(n) | Average O(1), worst O(n) |
| Delete by booking ID | O(n) | O(n) | Average O(1), worst O(n) |
| Storage | O(n) | O(n) plus node pointers | O(n + b), where b is bucket count |

## Benchmark interpretation and limitations

- The generated records are synthetic, not real customer data.
- All three structures use the same compact booking record fields and the same workload.
- Memory output estimates storage occupied by the data structure's record arrays/nodes and hash bucket array. It is not total process RAM and excludes allocator bookkeeping and runtime overhead.
- Timings depend on the computer, compiler, compiler options, and system load. Run more than once and report the actual output from the machine used for the project.
- The benchmark is separate from the interactive hotel application. The main application demonstrates live hotel operations; the benchmark demonstrates automated performance testing and CSV export.
