# Menu test results

Executed against the original uploaded team source (menu options 0–11), using GCC on Linux. These are output-marker checks, not exhaustive tests. Each numbered test starts a new program instance and includes any required setup.

| Test | Expected output markers | Actual check | Result |
|---|---|---|---|
| 01_Add_Court | Court added successfully. Court ID: 1 | All listed output markers found | PASS |
| 02_Remove_Court | Court removed successfully.; No courts available. | All listed output markers found | PASS |
| 03_Court_Schedule | Court Name: Football Court; Status: AVAILABLE; Time: 5:00 - 6:00 | All listed output markers found | PASS |
| 04_Make_Booking | Booking completed successfully.; Booking ID: 1001 | All listed output markers found | PASS |
| 05_Cancel_Booking | Booking cancelled successfully.; The next team in the waiting list has been moved to this session.; Booking ID: 1002; Team: Ahly | All listed output markers found | PASS |
| 06_Search_Booking | Booking Found; Team: Zamalek | All listed output markers found | PASS |
| 07_Update_Booking | Booking updated successfully.; Team: Arsenal | All listed output markers found | PASS |
| 08_Display_Bookings | Choose traversal:; Booking ID: 1001 | Team: Zamalek; Booking ID: 1002 | Team: Ahly | All listed output markers found | PASS |
| 09_Waiting_List | Waiting Teams: 1; Next Team: Ahly | All listed output markers found | PASS |
| 10_Cancellation_History | Cancellation Records: 1; Most Recent Cancellation: Booking ID 1001 | All listed output markers found | PASS |
| 11_Remove_Cancellation_Record | Removed the latest cancellation record for Booking ID: 1001; No cancellation history. | All listed output markers found | PASS |
| 00_Exit | Thank you for using the system. | All listed output markers found | PASS |
