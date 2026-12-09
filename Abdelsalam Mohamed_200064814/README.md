Main Application – Sports Facility Booking System

1. Student Information

Name: Abdelsalam Mohamed Abdelsalam Ahmed Abdeldayem  
Student ID: 200064814  
Course: CS212 – Data Structures  
CRN Practical Section: 7180  
Team Number: 56

2. Description

This part contains the main program for managing sports courts and bookings. Users can add courts, make or cancel bookings, update booking details, and manage waiting lists through a simple menu.

3. Files

- main.cpp: Contains the main menu and booking operations.
- Booking.h: Contains the shared data structures used by the program.
- Queue.h: Handles the waiting list for each session.
- LinkedList.h: Manages courts and their time slots.
- BST.h: Stores and searches active bookings.
- stack.h: Keeps records of cancelled bookings.

The additional header files are included to make the integrated application work together. They do not replace the original files in other team members' folders.

4. Main Operations

- Add and remove courts.
- Display court schedules.
- Make and cancel bookings.
- Search for bookings.
- Update booking details.
- Display active bookings.
- Manage waiting lists.
- View cancellation history.
- Display system statistics.

5. Data Structures

The application uses a Linked List for court sessions, a Queue for waiting teams, a BST for active bookings, and a Stack for cancellation records.

When a booking is cancelled, the next team in the waiting list gets the available session.

6. Shared Data

Booking.h contains the main structures used by the application: Session, WaitNode, Booking, and CancellationNode.

7. Testing

The application should be compiled and tested using its main menu. The main operations include adding courts, making bookings, cancelling bookings, updating records, and checking waiting-list promotion.

8. Libraries

The program uses standard C++ libraries for input, output, and handling text.

9. Compilation and Execution

Open CMD inside the project folder and run:

g++ -std=c++11 -Wall -Wextra main.cpp -o booking.exe

Then run:

booking.exe
