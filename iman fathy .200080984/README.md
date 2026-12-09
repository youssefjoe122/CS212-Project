 Stack (Cancellation History using Stack)

 Student Information

- Name: iman fathy
- Student ID: 200080984
- Project: Sports Facility Booking System
- Data Structure: Stack (Cancellation History)

 1. Description

The Stack is used in the Sports Facility Booking System to store the cancellation history of bookings.

Each cancelled booking is stored in one node called CancellationNode. Each node contains the booking ID, team name, court name, time, and a pointer to the next node.

The Stack follows the LIFO (Last In, First Out) principle. This means that the latest cancellation is stored at the top and will be removed first.

The implementation uses a linked list structure, where the top pointer points to the most recent cancellation record.

 2. Files

- Stack.h: Contains the CancellationNode structure, the global top pointer, and all Stack operation functions.
- Stack_test.cpp: Includes the Stack operations and an interactive menu-driven program to test them.
 3. Stack Operations

The Stack implementation includes:

- Push Cancellation: Adds a new cancellation record at the top of the Stack.
- Peek Cancellation: Returns the latest cancellation record without removing it.
- Stack Is Empty: Checks whether the Stack is empty.
- Stack Size: Counts and returns the number of cancellation records.
- Pop Cancellation: Removes the latest cancellation record from the Stack. If the Stack is empty, it displays an appropriate message.
- Display Cancellations: Displays all cancellation records, starting from the most recent one, and shows the total number of records.
- Clear Stack: Removes all nodes and releases the allocated memory.

 4. Stack Structure

The implementation uses a Stack based on a singly linked list with one main pointer:

1. Top: Points to the latest cancellation record in the Stack.

Each node contains:

- Booking ID.
- Team Name.
- Court Name.
- Time.
- Pointer to the next node.

New cancellation records are inserted at the beginning of the linked list, and the top pointer is updated to point to the new node.

When a cancellation record is removed, the top pointer moves to the next node.

5. Testing

The Stack functions can be tested using the following operations:

- Push Cancellation: Add multiple cancellation records and check that each new record becomes the top element.
- Peek Cancellation: Check that the latest cancellation record is returned without being removed.
- Stack Is Empty: Check the Stack before and after adding or removing records.
- Stack Size: Check that the number of records is counted correctly.
- Pop Cancellation: Remove the latest cancellation record and verify the LIFO principle.
- Display Cancellations: Display all stored cancellation records in the correct order.
- Clear Stack: Remove all records and check that the Stack becomes empty.

The implementation also handles the empty Stack case when attempting to pop or display cancellation records.

 6. Libraries Used

-<iostream> for input and output.
-<string> for storing team names, court names, and booking times.

The Stack was implemented manually using pointers and dynamic memory allocation without using the ready-made Stack data structure from the STL.

 7. Compilation and Execution

Include Stack.h in the main project file:

```cpp
#include "Stack.h"
```

Compile the main project file that contains `main()`:

```bash
g++ main.cpp -o SportsFacility
```

To run the program:

```bash
./SportsFacility
```

On Windows PowerShell:

```powershell
.\SportsFacility.exe
```
