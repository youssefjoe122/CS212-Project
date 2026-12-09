Main Application – Sports Facility Booking System

1. Student Information

Name: Abdelsalam Mohamed Abdelsalam Ahmed Abdeldayem  
Student ID: 200064814  
Course: CS212 – Data Structures  
Practical Section: 7180  
Team: 56

2. Description

This part contains the main menu and the operations used to manage courts, bookings, waiting lists, and cancellation records.

3. Files

- main.cpp: Main menu and booking operations.
- Booking.h: Shared definitions for the application records.
- Sorting.h: Sorting functions supplied by Abdallah Yasser.

4. Main Operations

Add and remove courts, display schedules, make and cancel bookings, search and update bookings, display waiting lists, view cancellation history, sort bookings, and display system statistics.

5. Data Structures

- Linked List: Stores court sessions.
- Queue: Stores waiting teams in FIFO order.
- BST: Stores active bookings by Booking ID.
- Stack: Stores cancelled bookings in LIFO order.

When a booking is cancelled, the next waiting team can receive the available session automatically.

6. Shared Data

Booking.h defines Session, WaitNode, Booking, and CancellationNode.

7. Testing

The application was compiled successfully using GCC and tested through its console menu.

Tests included adding and removing courts, booking, waiting-list promotion, searching, updating, moving bookings, cancellation history, sorting, and system statistics.

8. Libraries

The program uses the standard C++ iostream and string headers.

9. Compilation and Execution

Open CMD inside this folder and run:

g++ -std=c++11 -Wall -Wextra -Wpedantic main.cpp -o booking.exe

Then run:

booking.exe
