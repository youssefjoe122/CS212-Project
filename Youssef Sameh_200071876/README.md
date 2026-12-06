 Binary Search Tree (BST)
Student Information
- Name: Youssef Sameh
- Student ID: 200071876
- Project: Sports Facility Booking System
- Data Structure: Binary Search Tree

 1. Description
The Binary Search Tree (BST) is used in the Sports Facility Booking System to store and manage booking records.

Each booking is stored using its unique Booking ID as the key. This allows the system to search for, insert, and delete bookings efficiently.

 2. Files
- BST.h: Contains the Booking structure and all BST operations.
- BST_Test.cpp: Contains the testing program used to check the BST operations.

 3. BST Operations

The BST implementation includes:

- Insert: Adds a new booking according to its Booking ID.
- Search: Finds a booking using its ID.
- Delete: Removes a booking from the tree.
- Find Minimum: Finds the smallest Booking ID in a subtree.
- Inorder Traversal: Displays bookings in ascending order of their IDs.
- Preorder Traversal: Displays the root before its left and right subtrees.

Duplicate Booking IDs are not allowed.

 4. Deletion Cases

The delete operation handles three cases:

1. No Children: The node is deleted directly.
2. One Child: The node is replaced by its child.
3. Two Children: The node is replaced with the smallest node in its right subtree (Inorder Successor).

 5. Testing

The BST_Test.cpp file tests the following cases:

- Searching in an empty tree.
- Inserting multiple bookings.
- Inorder and Preorder traversals.
- Searching for an existing booking.
- Searching for a non-existing booking.
- Inserting a duplicate Booking ID.
- Deleting a node with no children.
- Deleting a node with one child.
- Deleting a node with two children.

All the listed tests were executed successfully.

 6. Libraries Used

- <iostream> for input and output.
- <string> for storing booking information.

The BST was implemented manually without using ready-made data structures such as `std::map`, `std::set`, or other built-in tree implementations.

 7. Compilation and Execution

To compile the testing file:

bash
g++ -std=c++11 BST_Test.cpp -o BST_Test


To run the program:

bash
./BST_Test


On Windows PowerShell:

powershell
.\BST_Test.exe
```

