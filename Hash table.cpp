#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>

using namespace std;

// ======================================================
// Registration Node
// Used for separate chaining collision handling
// ======================================================

class Registration
{
public:
    string state;          // State abbreviation
    string name;           // Registrant name
    Registration* next;    // Pointer to next node

    Registration(string s, string n)
    {
        state = s;
        name = n;
        next = nullptr;
    }
};

// ======================================================
// Record Structure
// Used when sorting records for printing
// ======================================================

struct Record
{
    string state;
    string name;
};

// ======================================================
// Hash Table Class
// ======================================================

class HashTable
{
private:
    vector<Registration*> table; // Bucket array
    int bucketCount;             // Number of buckets

public:

    // Constructor
    HashTable(int buckets)
    {
        bucketCount = buckets;
        table.resize(bucketCount, nullptr);
    }

    // ==================================================
    // Hash Function
    // Converts state abbreviation into bucket index
    // ==================================================

    int hashFunction(string state)
    {
        int sum = 0;

        // Add ASCII values of characters
        for (char c : state)
        {
            sum += c;
        }

        // Compress value into valid bucket index
        return sum % bucketCount;
    }

    // ==================================================
    // Insert Registration
    // Uses separate chaining for collisions
    // ==================================================

    void insert(string state, string name)
    {
        int index = hashFunction(state);

        Registration* newNode =
            new Registration(state, name);

        // Insert at beginning of linked list
        newNode->next = table[index];
        table[index] = newNode;
    }

    // ==================================================
    // Search for Registration
    // Returns true if found
    // ==================================================

    bool search(string state, string name)
    {
        int index = hashFunction(state);

        Registration* current = table[index];

        while (current != nullptr)
        {
            if (current->state == state &&
                current->name == name)
            {
                return true;
            }

            current = current->next;
        }

        return false;
    }

    // ==================================================
    // Collect all records from hash table
    // Used before sorting and printing
    // ==================================================

    vector<Record> getAllRecords()
    {
        vector<Record> records;

        for (int i = 0; i < bucketCount; i++)
        {
            Registration* current = table[i];

            while (current != nullptr)
            {
                records.push_back(
                    {
                        current->state,
                        current->name
                    });

                current = current->next;
            }
        }

        return records;
    }

    // ==================================================
    // Print all registrations
    // Sorted by State then Name
    // ==================================================

    void printRegistrations()
    {
        vector<Record> records = getAllRecords();

        sort(records.begin(),
            records.end(),
            [](Record a, Record b)
            {
                // If same state, sort by name
                if (a.state == b.state)
                {
                    return a.name < b.name;
                }

                // Otherwise sort by state
                return a.state < b.state;
            });

        cout << "\n===== REGISTRATIONS =====\n";

        for (auto r : records)
        {
            cout << r.state
                << " - "
                << r.name
                << endl;
        }
    }

    // ==================================================
    // Destructor
    // Frees all dynamically allocated memory
    // ==================================================

    ~HashTable()
    {
        for (int i = 0; i < bucketCount; i++)
        {
            Registration* current = table[i];

            while (current != nullptr)
            {
                Registration* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
};

// ======================================================
// Create Dataset File
// Generates 1000 registrations if file doesn't exist
// ======================================================

void createDataset(string filename)
{
    ifstream test(filename);

    if (test.good())
    {
        test.close();
        return;
    }

    test.close();

    ofstream out(filename);

    string states[] =
    {
        "IL","CA","TX","FL","NY",
        "OH","MI","WI","WA","AZ"
    };

    // Generate 1000 registrations
    for (int i = 1; i <= 1000; i++)
    {
        out << states[i % 10]
            << ",Registrant"
            << i
            << endl;
    }

    out.close();

    cout << "Dataset created successfully.\n";
}

// ======================================================
// Load Data Into Hash Table
// Returns insertion time in microseconds
// ======================================================

long long loadData(HashTable& table,
    string filename)
{
    ifstream in(filename);

    string line;

    auto start =
        chrono::high_resolution_clock::now();

    while (getline(in, line))
    {
        size_t comma = line.find(',');

        string state =
            line.substr(0, comma);

        string name =
            line.substr(comma + 1);

        table.insert(state, name);
    }

    auto stop =
        chrono::high_resolution_clock::now();

    in.close();

    return chrono::duration_cast
        <chrono::microseconds>
        (stop - start).count();
}

// ======================================================
// Main Program
// ======================================================

int main()
{
    string filename = "registrations.txt";

    // Create sample dataset if needed
    createDataset(filename);

    cout << "\n=====================================\n";
    cout << "HASH TABLE PERFORMANCE TEST\n";
    cout << "=====================================\n";

    // Test with 10 buckets
    HashTable table10(10);

    long long time10 =
        loadData(table10, filename);

    cout << "10 Buckets: "
        << time10
        << " microseconds\n";

    // Test with 100 buckets
    HashTable table100(100);

    long long time100 =
        loadData(table100, filename);

    cout << "100 Buckets: "
        << time100
        << " microseconds\n";

    // Test with 1000 buckets
    HashTable table1000(1000);

    long long time1000 =
        loadData(table1000, filename);

    cout << "1000 Buckets: "
        << time1000
        << " microseconds\n";

    int choice;

    do
    {
        cout << "\n=====================================\n";
        cout << "1. Print Registrations\n";
        cout << "2. Search Registration\n";
        cout << "3. Exit\n";
        cout << "Choice: ";

        cin >> choice;
        cin.ignore();

        switch (choice)
        {
        case 1:
            table1000.printRegistrations();
            break;

        case 2:
        {
            string state;
            string name;

            cout << "Enter State: ";
            getline(cin, state);

            cout << "Enter Name: ";
            getline(cin, name);

            if (table1000.search(state, name))
            {
                cout << "\nRegistration Found!\n";
            }
            else
            {
                cout << "\nRegistration Not Found!\n";
            }

            break;
        }

        case 3:
            cout << "\nProgram Ended.\n";
            break;

        default:
            cout << "\nInvalid Choice.\n";
        }

    } while (choice != 3);

    return 0;
}