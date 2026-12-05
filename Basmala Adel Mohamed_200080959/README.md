# Linked List (Court Schedule using Linked List)

## Student Information

- Name: Basmala Adel Mohamed
- Student ID: 200080959
- Project: Sports Facility Booking System
- Data Structure: Linked List (Court Schedule)

## 1. Description

The Linked List is used in the Sports Facility Booking System to store the schedule of the courts.

Each court has 4 time slots, and each time slot is stored in one node called Session. A Session contains the court information, the booking status, the booking ID, and the pointers of the waiting Queue of that time slot.

The Linked List is a singly linked list. New sessions are added at the end of the list, and the head pointer points to the first session.

## 2. Files

- LinkedList.h: Contains the WaitNode structure, the Session structure, the global declarations, and the function prototypes.
- LinkedList_menu_test.cpp: Contains all Linked List operations and the menu-driven test program.
- ScreenShot_test1.md: Contains Test Case 1 (inputs, expected results, actual results, and screenshots).
- ScreenShot_test2.md: Contains Test Case 2 (inputs, expected results, actual results, and screenshots).

## 3. Linked List Operations

The Linked List implementation includes:

- Add Session: Adds a new session at the end of the list.
- Find Session: Searches for a session using the court ID and the slot number.
- Delete Session: Removes one session from the list (only if it is free and no team is waiting for it).
- Court Name Exists: Checks whether a court name is already used.
- Display Sessions: Displays the court schedule with the booking status and the number of waiting teams.
- Add Court: Creates a new court with 4 sessions.
- Remove Court: Removes all the sessions of a court after checking that none of them is booked or has waiting teams.
- Clear Sessions: Removes all nodes and releases the allocated memory.

## 4. Linked List Structure

The implementation uses a singly Linked List with one main pointer:

1. Head: Points to the first session in the list.

Each node contains:

- Court ID and Court Name.
- Slot Number.
- Booking status and Booking ID.
- Front and Rear pointers of the waiting Queue.
- Pointer to the next node.

## 5. Testing

The test program is menu-driven. Besides the Linked List operations, it contains two helper options that simulate the other parts of the project: booking or freeing a session, and adding a waiting team.

Two test cases were executed. Each one is documented in its own file:

- **ScreenShot_test1.md (Test Case 1):** Adding two courts, displaying the court schedule, and finding existing and non-existing sessions.
- **ScreenShot_test2.md (Test Case 2):** Preventing the removal of a court that has a booked session or a waiting team, removing a court from the middle of the list, and rejecting a duplicate court name, a non-existing court, and invalid input.

All the listed test cases were executed successfully.

## 6. Libraries Used

- `<iostream>` for input and output.
- `<string>` for storing court names and team names.
- `<cstdlib>` for the exit function.

The Linked List was implemented manually using pointers without using ready-made data structures.

## 7. Compilation and Execution

Put LinkedList.h and LinkedList_menu_test.cpp in the same folder. The test file includes the header:

```cpp
#include "LinkedList.h"
```

Compile the file that contains `main()`, then run the generated program:

```bash
g++ LinkedList_menu_test.cpp -o LinkedList_Test
```

To run the program:

```bash
./LinkedList_Test
```

On Windows PowerShell:

```powershell
.\LinkedList_Test.exe
```
