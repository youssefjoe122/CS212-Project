# Linked List (Court Schedule using Linked List)

## Student Information

- Name:Basmala Adel Mohamed
- Student ID:200080959
- Project: Sports Facility Booking System
- Data Structure: Linked List (Court Schedule)

## 1. Description

The Linked List is used in the Sports Facility Booking System to store the schedule of the courts.

Each court has 4 time slots, and each time slot is stored in one node called Session. A Session contains the court information, the booking status, the booking ID, and the pointers of the waiting Queue of that time slot.

The Linked List is a singly linked list. New sessions are added at the end of the list, and the head pointer points to the first session.

## 2. Files

- LinkedList.h: Contains the WaitNode structure, the Session structure, the global declarations, and the function prototypes.
- LinkedList_test.cpp: Contains all Linked List operations and the automatic test program.
- LinkedList_Functions_Report.pdf: Explains the Linked List functions and their time complexity.
- Two_Test_Cases_Screenshots.pdf: Contains screenshots showing the testing results.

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

The test program runs automatically (no keyboard input is needed) and prints PASS or FAIL for every check.

The program tests the following cases:

- Displaying an empty list.
- Adding courts to the list.
- Finding existing and non-existing sessions.
- Rejecting a court with a duplicate name.
- Preventing the removal of a court that has a booked session.
- Preventing the removal of a court that has a waiting team.
- Removing a court from the middle of the list.
- Removing a court that does not exist.
- Deleting the first session and the last session.
- Deleting a session that has a waiting team or does not exist.
- Clearing the whole list.

All the listed test cases were executed successfully (25 of 25 checks passed).

## 6. Libraries Used

- `<iostream>` for input and output.
- `<string>` for storing court names and team names.
- `<cstdlib>` for the exit function.
- `<sstream>` for giving automatic input to the test program.

The Linked List was implemented manually using pointers without using ready-made data structures.

## 7. Compilation and Execution

Put LinkedList.h and LinkedList_test.cpp in the same folder. The test file includes the header:

```cpp
#include "LinkedList.h"
```

Compile the file that contains `main()`, then run the generated program:

```bash
g++ LinkedList_test.cpp -o LinkedList_Test
```

To run the program:

```bash
./LinkedList_Test
```

On Windows PowerShell:

```powershell
.\LinkedList_Test.exe
```
