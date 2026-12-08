# Sports Facility Booking System – Project 56
CS212 – Data Structures | Abdallah contribution: Sorting, Testing and Documentation

## Build and run
Open the folder containing the team's original C++ source in Visual Studio Code. With a C++ compiler installed, open Terminal > New Terminal and run (Windows PowerShell):

```powershell
g++ -std=c++11 -Wall -Wextra Sports_Facility_Booking.cpp -o booking.exe
.\booking.exe
```

Use the actual source filename if it differs in the shared repository.

## Main menu
1. Add New Court
2. Remove Court
3. Display Court Schedule
4. Make a Booking
5. Cancel a Booking
6. Search for a Booking
7. Update a Booking
8. Display All Bookings (Inorder / Preorder Traversal)
9. Display Waiting List
10. Display Cancellation History
11. Remove Latest Cancellation Record

0\. Exit
## Sorting contribution
Sorting.h contains a manually implemented basic Bubble Sort for active bookings by Booking ID or team name. The algorithm rearranges pointers in a temporary array, not the original BST. The original team menu does not expose this module; integration in the final shared program should be verified with the team.

## Testing
The Menu_Tests folder contains input and actual output files for each menu operation, plus Test_Results.md and Test_Cases.csv. Menu_Screenshots contains 13 screenshots from the Windows VS Code execution (main menu and all 12 choices). The earlier Tests and Screenshots folders, if present, are separate sorting-module evidence from the standalone integrated test version. Each test starts with a fresh program instance. For Windows PowerShell, run an input file from the source directory (adjust the path to the Tests folder if it is elsewhere):

```powershell
cmd /c ".\booking.exe < Menu_Tests\01_Add_Court_input.txt"
```

The recorded menu tests were executed with GCC on Linux. The Windows screenshots document a single continuous session; Windows_Scenario_input.txt reproduces its inputs. Linux_Replay_output.txt records a separate replay against the original uploaded source. The individual Linux tests use their own inputs and need not match the screenshots exactly. Keep earlier sorting-module evidence separate from the original-menu evidence. Duplicate booking IDs are generated automatically and were not directly tested by these menu tests.

## Limitations
The unbalanced BST can become a chain because IDs increase sequentially. Data is stored in memory only. Basic Bubble Sort has O(n^2) time complexity. The original input helpers accept numeric prefixes and do not handle EOF safely. No changes to the original team source were made for these tests.
