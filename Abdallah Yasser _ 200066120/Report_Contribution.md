# Sorting and Testing – Abdallah
The application stores active bookings in a binary search tree and court sessions in a linked list. The sorting module counts active bookings, collects pointers using preorder traversal, then applies a manually implemented Bubble Sort. The selected comparison is either booking ID or team name. Adjacent pointers are exchanged, preserving all original tree links and booking records. The algorithm uses the standard two nested loops without early termination. Bubble Sort was selected for simplicity and because it is listed in the official CS212 course description. Inorder already displays ascending IDs; sorting by team name provides a different useful view.

| Operation | Time | Auxiliary space |
|---|---|---|
| Count and collect | O(n) | O(h) recursion plus O(n) array |
| Bubble Sort best | O(n²) | O(1) excluding array |
| Bubble Sort average/worst | O(n²) | O(1) excluding array |
| Overall display | O(n²) best and worst | O(n+h) = O(n) |
| BST search/insert/delete | O(h), worst O(n) | O(h) recursive stack |
| Linked list search/delete | O(s) | O(1) |
| Linked list append | O(s) | O(1) |
| Queue enqueue/dequeue/front | O(1) | O(1) |
| Queue size/display | O(q) | O(1) |
| Stack push/pop/peek | O(1) | O(1) |
| Stack size/display | O(c) | O(1) |

n = active bookings; h = tree height; s = sessions; q = waiting requests in a session; c = cancellation records. String comparisons and output costs depend on text length; the table assumes bounded field lengths. The complete integrated operations also include session searches and queue/stack work.

Testing evidence: Menu_Tests/Test_Cases.csv maps the 13 actual Windows VS Code screenshots in Menu_Screenshots to their inputs and observed results. All 12 menu choices passed the demonstrated scenarios. Independent GCC test outputs and the continuous-session replay are in Menu_Tests. Earlier Tests and Screenshots, if retained, refer to a separate sorting-enabled test version. Sorting.h is not exposed by the original team menu; its integration into the final team program is not confirmed. Limitations: unbalanced BST, in-memory storage, quadratic sorting. The original code allows identical team names and repeated wait requests; confirm business rules before changing them. Duplicate-ID guard in BST is not directly exercised by menu tests. The final consolidated team report and final integration verification remain team deliverables.
