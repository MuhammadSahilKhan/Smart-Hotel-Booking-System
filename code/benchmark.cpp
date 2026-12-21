
#include <iostream>
#include <chrono>
using namespace std;

const int SIZE = 50000;
const int SEARCH_TIMES = 10000;

// Dynamic Array
void arrayTest()
{
    int* arr = new int[SIZE];

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < SIZE; i++)
        arr[i] = i + 1001;

    auto end = std::chrono::high_resolution_clock::now();

    cout << "\nDynamic Array Insertion: "
         << std::chrono::duration<double, std::milli>(end - start).count()
         << " ms";

    volatile int result = 0;
    int key = 1001 + SIZE - 1;

    start = std::chrono::high_resolution_clock::now();

    for (int j = 0; j < SEARCH_TIMES; j++)
    {
        for (int i = 0; i < SIZE; i++)
        {
            if (arr[i] == key)
            {
                result = arr[i];
                break;
            }
        }
    }

    end = std::chrono::high_resolution_clock::now();

    cout << "\nDynamic Array Search: "
         << std::chrono::duration<double, std::milli>(end - start).count()
         << " ms";

    delete[] arr;
}

// Singly Linked List
struct Node
{
    int data;
    Node* next;
};

void linkedListTest()
{
    Node* head = NULL;
    Node* tail = NULL;

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < SIZE; i++)
    {
        Node* newNode = new Node;
        newNode->data = i + 1001;
        newNode->next = NULL;

        if (head == NULL)
            head = newNode;
        else
            tail->next = newNode;

        tail = newNode;
    }

    auto end = std::chrono::high_resolution_clock::now();

    cout << "\nLinked List Insertion: "
         << std::chrono::duration<double, std::milli>(end - start).count()
         << " ms";

    volatile int result = 0;
    int key = 1001 + SIZE - 1;

    start = std::chrono::high_resolution_clock::now();

    for (int j = 0; j < SEARCH_TIMES; j++)
    {
        Node* current = head;

        while (current != NULL)
        {
            if (current->data == key)
            {
                result = current->data;
                break;
            }

            current = current->next;
        }
    }

    end = std::chrono::high_resolution_clock::now();

    cout << "\nLinked List Search: "
         << std::chrono::duration<double, std::milli>(end - start).count()
         << " ms";

    while (head != NULL)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

// Hash Table
void hashTableTest()
{
    const int TABLE_SIZE = 100003;
    int* table = new int[TABLE_SIZE];

    for (int i = 0; i < TABLE_SIZE; i++)
        table[i] = -1;

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < SIZE; i++)
    {
        int id = i + 1001;
        int index = id % TABLE_SIZE;

        while (table[index] != -1)
            index = (index + 1) % TABLE_SIZE;

        table[index] = id;
    }

    auto end = std::chrono::high_resolution_clock::now();

    cout << "\nHash Table Insertion: "
         << std::chrono::duration<double, std::milli>(end - start).count()
         << " ms";

    volatile int result = 0;
    int key = 1001 + SIZE - 1;

    start = std::chrono::high_resolution_clock::now();

    for (int j = 0; j < SEARCH_TIMES; j++)
    {
        int index = key % TABLE_SIZE;

        while (table[index] != -1)
        {
            if (table[index] == key)
            {
                result = table[index];
                break;
            }

            index = (index + 1) % TABLE_SIZE;
        }
    }

    end = std::chrono::high_resolution_clock::now();

    cout << "\nHash Table Search: "
         << std::chrono::duration<double, std::milli>(end - start).count()
         << " ms\n";

    delete[] table;
}

int main()
{
    cout << "HOTEL BOOKING SYSTEM PERFORMANCE TEST\n";
    cout << "Records: " << SIZE;
    cout << "\nSearch Repetitions: " << SEARCH_TIMES << "\n";

    arrayTest();
    linkedListTest();
    hashTableTest();

    cout << "\n\nBenchmark completed successfully!\n";

    return 0;
}
