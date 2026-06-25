# Hash Table Project

This project is a C++ console application that demonstrates a hash table using separate chaining to store registration records.

## What the program does

- Creates a sample dataset file named `registrations.txt` if it does not already exist.
- Inserts 1,000 registration records into hash tables with different bucket sizes: 10, 100, and 1,000.
- Measures and displays the insertion time for each table size.
- Allows the user to:
  - print all registrations in sorted order
  - search for a specific registration
  - exit the program

## Project files

- `Hash table.cpp` - Main implementation of the hash table and program logic
- `Hash table.sln` - Visual Studio solution file
- `Hash table.vcxproj` - Visual Studio project file

## How to run

### With Visual Studio

1. Open `Hash table.sln` in Visual Studio.
2. Build the solution.
3. Run the program.

### With a C++ compiler

If you have a compiler such as `g++` installed, you can compile and run it with:

```bash
g++ "Hash table.cpp" -o hash_table
./hash_table
```

## Notes

The program stores registrations using a state abbreviation and a registrant name, then sorts and displays them by state and name.
