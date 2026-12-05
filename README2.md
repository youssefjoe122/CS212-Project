# Sports Facility Booking System

A C++ console application for the CS212 Data Structures course (Project 56). It manages sports courts and their bookings through a menu. All data structures are implemented manually (no ready-made STL containers).

## 1. About the Project

The system stores a schedule of courts. Each court has 4 time slots (2:00-3:00, 3:00-4:00, 4:00-5:00, and 5:00-6:00). Users can add or remove courts, book a time slot, cancel or update a booking, search for a booking, and display the schedule and the booking records.

If a time slot is already booked, the team is added to the waiting list of that slot. When the booking is cancelled or moved, the first waiting team receives the slot automatically with a new Booking ID.

## 2. Data Structures Used

- **Linked List:** Stores the court schedule. Each node (Session) is one time slot of one court.
- **Queue:** Stores the waiting list of each time slot (first come, first served).
- **Binary Search Tree (BST):** Stores all the bookings ordered by Booking ID for search, update, and delete.
- **Stack:** Stores the cancellation history (the last cancelled booking is on the top).
- **Sorting:** Displays the active bookings sorted by Booking ID or by team name (in `Sorting.h`).

## 3. Setup

1. Install a C++ compiler such as `g++` (MinGW on Windows, or the default compiler on Linux/macOS). Visual Studio can also be used.
2. Download or clone this repository.
3. Keep `Sports_Facility_Booking.cpp` and `Sorting.h` in the same folder.
4. Open the folder in a code editor or in a terminal.

## 4. Compile

Open a terminal in the project folder and run:

```bash
g++ -std=c++11 Sports_Facility_Booking.cpp -o Sports_Facility_Booking
```

If the compilation succeeds, nothing is printed and the executable file is created.

In Visual Studio: create a C++ Console App, remove the default source file, add the two files, then build and run (Ctrl + F5).

## 5. Run

Windows (PowerShell):

```powershell
.\Sports_Facility_Booking.exe
```

Linux / macOS:

```bash
./Sports_Facility_Booking
```

## 6. How to Use the Main Functions

The program shows a menu. Type the number of an option and press Enter.

| Option | Function |
|---|---|
| 1 | Add a new court (it creates 4 time slots; the Court ID is given automatically starting from 1) |
| 2 | Remove a court (not allowed if it has a booking or a waiting team) |
| 3 | Display the court schedule (status of every time slot and the number of waiting teams) |
| 4 | Make a booking (enter Court ID, Slot Number 1-4, and Team Name; the Booking ID starts from 1001) |
| 5 | Cancel a booking (it is saved in the Stack and the first waiting team takes the slot) |
| 6 | Search for a booking by Booking ID |
| 7 | Update a booking (change the team name, or move it to another court and time slot) |
| 8 | Display all bookings (Inorder or Preorder traversal of the BST) |
| 9 | Display the waiting list of a time slot |
| 10 | Display the cancellation history |
| 11 | Remove the latest cancellation record |
| 12 | Display the active bookings sorted by Booking ID (1) or by team name (2) |
| 0 | Exit |

### Quick example

1. Choose `1` and enter a court name (for example `Football`). Court ID 1 is created.
2. Choose `4`, then enter Court ID `1`, Slot Number `1`, and Team Name `Eagles`. The system prints Booking ID 1001.
3. Choose `4` again with the same court and slot and the team name `Pandas`. The system says the slot is booked and adds the team to the waiting list.
4. Choose `5` and enter Booking ID `1001`. The booking is cancelled, and Pandas receives the slot with a new Booking ID.
5. Choose `3` to display the schedule, `12` to display the sorted bookings, or `0` to exit.

### Input rules

- Menu choices, IDs, and slot numbers must be whole numbers. Letters are rejected and the program asks again.
- The slot number must be between 1 and 4.
- Names cannot be empty.

## 7. Project Structure

- `Sports_Facility_Booking.cpp`: the main program that combines all the parts.
- `Sorting.h`: the sorting part.
- Team member folders: each folder contains the member's part, its test program, README, and test screenshots.
  - `Ahmed Mahmoud_200071898`: Queue
  - `Basmala Adel Mohamed_200080959`: Linked List
  - `Youssef Sameh_200071876`: Binary Search Tree
  - `Abdallah Yasser_200066120`: Sorting, testing, and documentation
  - `Abdelsalam Mohamed_200064814`: Main program (menu and booking operations)
  - `iman fathy_200080984`: Stack (cancellation history)

## 8. Limitations

- The BST is not balanced. It can become a chain because Booking IDs increase one by one, so searching can take O(n) in the worst case.
- Data is stored in memory only and is lost when the program closes.
- Bubble Sort takes O(n^2) time.
- A number followed by letters (for example `3abc`) is read as the number 3.
- Court IDs and Booking IDs are not limited to a range, so a wrong ID gives a "not found" message.
- Court names and team names can be repeated.

## 9. Course Information

- Course: CS212 - Data Structures
- Project: Sports Facility Booking System
- Language: C++
