#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <cstdlib>
#include <iomanip>

using namespace std;
using namespace std::chrono;

struct BookingRecord
{
    int bookingID;
    int roomNumber;
    int customerNumber;
};

// Structure 1: Dynamic array. Search and deletion are linear.
class DynamicArray
{
private:
    BookingRecord* data;
    int count;
    int capacity;

    void grow()
    {
        int newCapacity = capacity * 2;
        BookingRecord* temp = new BookingRecord[newCapacity];
        for (int i = 0; i < count; i++) temp[i] = data[i];
        delete[] data;
        data = temp;
        capacity = newCapacity;
    }
public:
    DynamicArray(int initialCapacity = 8) : count(0), capacity(initialCapacity)
    { data = new BookingRecord[capacity]; }
    ~DynamicArray() { delete[] data; }

    bool insert(const BookingRecord& record)
    {
        if (count == capacity) grow();
        data[count++] = record;
        return true;
    }
    BookingRecord* search(int id)
    {
        for (int i = 0; i < count; i++)
            if (data[i].bookingID == id) return &data[i];
        return NULL;
    }
    bool remove(int id)
    {
        for (int i = 0; i < count; i++)
            if (data[i].bookingID == id)
            {
                for (int j = i; j < count - 1; j++) data[j] = data[j + 1];
                count--;
                return true;
            }
        return false;
    }
    unsigned long long memoryBytes() const
    { return (unsigned long long)capacity * sizeof(BookingRecord); }
};

// Structure 2: Singly linked list. Search and deletion are linear.
struct ListNode
{
    BookingRecord record;
    ListNode* next;
};

class BookingLinkedList
{
private:
    ListNode* head;
    ListNode* tail;
    int count;
public:
    BookingLinkedList() : head(NULL), tail(NULL), count(0) {}
    ~BookingLinkedList()
    {
        while (head != NULL) { ListNode* temp = head; head = head->next; delete temp; }
    }
    bool insert(const BookingRecord& record)
    {
        ListNode* node = new ListNode;
        node->record = record; node->next = NULL;
        if (head == NULL) head = node; else tail->next = node;
        tail = node;
        count++;
        return true;
    }
    BookingRecord* search(int id)
    {
        ListNode* p = head;
        while (p != NULL) { if (p->record.bookingID == id) return &p->record; p = p->next; }
        return NULL;
    }
    bool remove(int id)
    {
        ListNode* p = head; ListNode* previous = NULL;
        while (p != NULL)
        {
            if (p->record.bookingID == id)
            {
                if (previous == NULL) head = p->next; else previous->next = p->next;
                if (p == tail) tail = previous;
                delete p; count--; return true;
            }
            previous = p; p = p->next;
        }
        return false;
    }
    unsigned long long memoryBytes() const
    { return (unsigned long long)count * sizeof(ListNode); }
};

// Structure 3: Hash table with separate chaining, matching the hotel application.
struct HashEntry
{
    BookingRecord record;
    HashEntry* next;
};

class BookingHashTable
{
private:
    HashEntry** buckets;
    int bucketCount;
    int count;
    int hashFunction(int id) const { return id % bucketCount; }
    void rehash()
    {
        int oldCount = bucketCount;
        HashEntry** oldBuckets = buckets;
        bucketCount *= 2;
        buckets = new HashEntry*[bucketCount];
        for (int i = 0; i < bucketCount; i++) buckets[i] = NULL;
        for (int i = 0; i < oldCount; i++)
        {
            HashEntry* p = oldBuckets[i];
            while (p != NULL)
            {
                HashEntry* next = p->next;
                int index = hashFunction(p->record.bookingID);
                p->next = buckets[index]; buckets[index] = p; p = next;
            }
        }
        delete[] oldBuckets;
    }
public:
    BookingHashTable() : bucketCount(16), count(0)
    {
        buckets = new HashEntry*[bucketCount];
        for (int i = 0; i < bucketCount; i++) buckets[i] = NULL;
    }
    ~BookingHashTable()
    {
        for (int i = 0; i < bucketCount; i++)
        {
            HashEntry* p = buckets[i];
            while (p != NULL) { HashEntry* temp = p; p = p->next; delete temp; }
        }
        delete[] buckets;
    }
    bool insert(const BookingRecord& record)
    {
        if ((double)(count + 1) / bucketCount > 0.75) rehash();
        int index = hashFunction(record.bookingID);
        HashEntry* node = new HashEntry;
        node->record = record; node->next = buckets[index]; buckets[index] = node;
        count++; return true;
    }
    BookingRecord* search(int id)
    {
        int index = hashFunction(id); HashEntry* p = buckets[index];
        while (p != NULL) { if (p->record.bookingID == id) return &p->record; p = p->next; }
        return NULL;
    }
    bool remove(int id)
    {
        int index = hashFunction(id); HashEntry* p = buckets[index]; HashEntry* previous = NULL;
        while (p != NULL)
        {
            if (p->record.bookingID == id)
            {
                if (previous == NULL) buckets[index] = p->next; else previous->next = p->next;
                delete p; count--; return true;
            }
            previous = p; p = p->next;
        }
        return false;
    }
    unsigned long long memoryBytes() const
    { return (unsigned long long)bucketCount * sizeof(HashEntry*) + (unsigned long long)count * sizeof(HashEntry); }
};

typedef high_resolution_clock Clock;
static volatile int resultSink = 0;

struct Metrics
{
    string structure;
    int records;
    double insertionMs;
    double searchMs;
    double mixedMs;
    unsigned long long estimatedBytes;
};

template <typename Structure>
Metrics runTest(const string& name, int size, int operations)
{
    Structure ds;
    Metrics m; m.structure = name; m.records = size;
    Clock::time_point start = Clock::now();
    for (int i = 0; i < size; i++)
    {
        BookingRecord r; r.bookingID = 1001 + i; r.roomNumber = (i % 500) + 1; r.customerNumber = i + 1;
        ds.insert(r);
    }
    Clock::time_point finish = Clock::now();
    m.insertionMs = duration<double, milli>(finish - start).count();

    // Search existing IDs in a deterministic pattern shared by every structure.
    start = Clock::now();
    for (int i = 0; i < operations; i++)
    {
        int key = 1001 + ((i * 7919) % size);
        BookingRecord* found = ds.search(key);
        if (found != NULL) resultSink = found->bookingID;
    }
    finish = Clock::now();
    m.searchMs = duration<double, milli>(finish - start).count();

    // Same mixed workload for every structure: 1 search, 1 insert, 1 search, 1 delete.
    start = Clock::now();
    int base = 1001 + size;
    for (int i = 0; i < operations / 4; i++)
    {
        int existingID = 1001 + (i % size);
        BookingRecord* found = ds.search(existingID);
        if (found != NULL) resultSink = found->bookingID;
        BookingRecord extra; extra.bookingID = base + i; extra.roomNumber = (i % 500) + 1; extra.customerNumber = size + i + 1;
        ds.insert(extra);
        found = ds.search(extra.bookingID);
        if (found != NULL) resultSink = found->bookingID;
        ds.remove(extra.bookingID);
    }
    finish = Clock::now();
    m.mixedMs = duration<double, milli>(finish - start).count();
    m.estimatedBytes = ds.memoryBytes();
    return m;
}


void generateDataset()
{
    ofstream file("hotel_dataset.csv");

    if (!file)
    {
        cout << "Could not create dataset file!";
        return;
    }

    file << "BookingID,CustomerName,Phone,RoomNumber,Active\n";

    for (int i = 0; i < 100000; i++)
    {
        int bookingID = 1001 + i;
        int customerNumber = i + 1;
        int roomNumber = (i % 500) + 1;

        file << bookingID << ","
             << "Customer" << customerNumber << ","
             << "03000000000,"
             << roomNumber << ","
             << 1 << "\n";
    }

    file.close();

    cout << "\n100,000 booking records generated!";
    cout << "\nFile saved as hotel_dataset.csv\n";
}

int main()
{

    generateDataset();
    const int sizes[] = {10000, 25000, 50000, 100000};
    const int sizeCount = 4;
    const int searchRepetitions = 1000;
    const int mixedOperations = 10000;
    Metrics results[sizeCount * 3];
    int position = 0;

    cout << "SMART HOTEL BOOKING SYSTEM - DATA STRUCTURE BENCHMARK\n";
    cout << "Same booking-ID dataset and operation pattern for all structures.\n";
    cout << "Search repetitions: " << searchRepetitions << " | Mixed operations: " << mixedOperations << "\n\n";

    for (int s = 0; s < sizeCount; s++)
    {
        int n = sizes[s];
        cout << "Testing " << n << " records...\n";
        results[position++] = runTest<DynamicArray>("Dynamic Array", n, searchRepetitions);
        results[position++] = runTest<BookingLinkedList>("Singly Linked List", n, searchRepetitions);
        results[position++] = runTest<BookingHashTable>("Hash Table (Chaining)", n, searchRepetitions);
    }

    ofstream csv("benchmark_results.csv");
    if (!csv)
    {
        cout << "Could not create benchmark_results.csv\n";
        return 1;
    }
    csv << "Structure,Records,Insertion_ms,Search_1000_ms,Mixed_10000_ops_ms,Estimated_Memory_Bytes\n";
    cout << "\n" << left << setw(23) << "Structure" << right << setw(10) << "Records"
         << setw(15) << "Insert(ms)" << setw(15) << "Search(ms)" << setw(15) << "Mixed(ms)" << setw(20) << "Memory(bytes)" << "\n";
    for (int i = 0; i < position; i++)
    {
        Metrics& m = results[i];
        csv << m.structure << "," << m.records << "," << fixed << setprecision(6)
            << m.insertionMs << "," << m.searchMs << "," << m.mixedMs << "," << m.estimatedBytes << "\n";
        cout << left << setw(23) << m.structure << right << setw(10) << m.records
             << setw(15) << fixed << setprecision(3) << m.insertionMs
             << setw(15) << m.searchMs << setw(15) << m.mixedMs
             << setw(20) << m.estimatedBytes << "\n";
    }
    csv.close();
    cout << "\nCSV exported: benchmark_results.csv\n";
    cout << "Memory is an estimate of data-structure storage, not total process RAM.\n";
    cout << "Timing values are measurements from this run; repeat the program for more trials.\n";

    cout << "\nBenchmark completed.\n";
    return 0;
}