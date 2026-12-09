# Queue (Waiting List using Linked List)

## Student Information
- Name: Ahmed Mahmoud
- Student ID: 200071898
- Project: Sports Facility Booking System
- Data Structure: Queue using Linked List

## 1. Description
The Queue is used in the Sports Facility Booking System to manage teams waiting for a court booking.

Each waiting team is stored in a node containing a unique Request ID and the Team Name.

The Queue follows the FIFO (First In, First Out) principle. This means that the first team added to the waiting list will be the first team removed.

## 2. Files
- Queue_test: Contains the WaitNode structure, Session structure, and all Queue operations.
- Queue_Functions_Report.pdf: Explains the Queue functions and their time complexity.
- Two_Test_Cases_Screenshots.pdf: Contains screenshots showing the testing results.

## 3. Queue Operations

The Queue implementation includes:

- Enqueue: Adds a new team to the end of the waiting list.
- Dequeue: Removes the first team from the waiting list.
- Front: Returns the first team without removing it.
- Is Empty: Checks whether the waiting list is empty.
- Size: Counts the number of teams in the waiting list.
- Display: Displays all teams in the waiting list.
- Clear Queue: Removes all nodes and releases the allocated memory.

## 4. Queue Structure

The implementation uses a Linked List with two pointers:

1. Front: Points to the first node in the Queue.
2. Rear: Points to the last node in the Queue.

Each node contains:
- Request ID.
- Team Name.
- Pointer to the next node.

## 5. Testing

The program tests the following cases:

- Adding multiple teams to the waiting list.
- Displaying all teams.
- Checking the Queue size.
- Displaying the first team.
- Removing the first team.
- Checking the FIFO principle.
- Removing teams until the Queue becomes empty.
- Attempting to remove a team from an empty Queue.
- Starting a new test case.

All the listed test cases were executed successfully.

## 6. Libraries Used

- `<iostream>` for input and output.
- `<string>` for storing team names.

The Queue was implemented manually using a Linked List without using ready-made Queue data structures or additional libraries.

## 7. Compilation and Execution

To use the Queue implementation, include the header in the main source file:

```cpp
#include "Queue_test"
```

Compile the main `.cpp` file (the file that contains `main()`), then run the generated program:

To run the program:

```bash
./Queue_Test
```

On Windows PowerShell:

```powershell
.\Queue_Test.exe
```
