# Sports Facility Booking System – Project 56
CS212 – Data Structures | Abdallah contribution: Sorting, Testing and Documentation

## Build and run
Keep Sorting.h and Sports_Facility_Booking.cpp in the same directory. In Visual Studio create a C++ Console App, remove the default main source and add these two files. Build and run (Ctrl+F5). GCC alternative:
```sh
g++ -std=c++11 -Wall -Wextra Sports_Facility_Booking.cpp -o sports
./sports
```
Option 12 displays active bookings sorted by ID (1) or team name (2). Names are case-sensitive. Sorting only changes a temporary array of pointers, not the BST. Cancelled bookings are excluded; promoted waiting teams appear as active bookings.

## Testing
Tests/Test_Cases.csv lists executed console tests; numbered input/output files contain actual runs from GCC. Duplicate IDs are generated automatically and cannot be entered via the menu; direct duplicate-ID testing is not included. Repeated team names are allowed in the supplied code, including repeat requests for a booked slot. Screenshots from Visual Studio still need to be captured by the team.

## Limitations
The unbalanced BST can become a chain because IDs increase sequentially. Data is in memory only. Bubble sort is quadratic in all cases. Original input helpers do not handle EOF safely and accept numeric prefixes; original team code was left unchanged apart from menu integration.
