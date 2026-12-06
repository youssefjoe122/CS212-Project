
#include <iostream>
#include <string>
#include "BST.h"
using namespace std;

Booking* root = nullptr;

string timeSlots[] = {
    "2:00 - 3:00",
    "3:00 - 4:00",
    "4:00 - 5:00",
    "5:00 - 6:00"
};

Booking* createBooking(int id, string team) {
    Booking* newBooking = new Booking;

    newBooking->bookingID = id;
    newBooking->teamName = team;
    newBooking->courtID = 1;
    newBooking->courtName = "Court A";
    newBooking->slotNumber = 0;
    newBooking->left = nullptr;
    newBooking->right = nullptr;

    return newBooking;
}

void clearTree(Booking* node) {
    if (node == nullptr) {
        return;
    }

    clearTree(node->left);
    clearTree(node->right);
    delete node;
}

int main() {

    cout << "BST Test\n";


    cout << "\nEmpty tree:\n";

    if (searchBooking(root, 1001) == nullptr) {
        cout << "Booking not found.\n";
    }

    root = deleteBooking(root, 1001);

    
    root = insertBooking(root, createBooking(1002, "Team B"));
    root = insertBooking(root, createBooking(1001, "Team A"));
    root = insertBooking(root, createBooking(1003, "Team C"));

    cout << "\nInorder:\n";
    inorderTraversal(root);

    cout << "\n\nPreorder:\n";
    preorderTraversal(root);

    
    cout << "\n\nSearch for 1001:\n";

    Booking* result = searchBooking(root, 1001);

    if (result != nullptr) {
        cout << "Booking found: " << result->teamName << "\n";
    } else {
        cout << "Booking not found.\n";
    }

    cout << "\nSearch for 1005:\n";

    result = searchBooking(root, 1005);

    if (result == nullptr) {
        cout << "Booking not found.\n";
    }

    
    cout << "\nDuplicate ID:\n";
    root = insertBooking(root, createBooking(1002, "Team D"));

    
    cout << "\nDelete a booking with no children:\n";

    root = deleteBooking(root, 1001);

    if (searchBooking(root, 1001) == nullptr) {
        cout << "Booking deleted.\n";
    }

    clearTree(root);
    root = nullptr;

    
    cout << "\nDelete a booking with one child:\n";

    root = insertBooking(root, createBooking(1002, "Team B"));
    root = insertBooking(root, createBooking(1001, "Team A"));
    root = insertBooking(root, createBooking(1000, "Team C"));

    root = deleteBooking(root, 1001);

    if (searchBooking(root, 1001) == nullptr &&
    searchBooking(root, 1000) != nullptr) {
    cout << "Booking deleted and child still exists.\n";
}

    clearTree(root);
    root = nullptr;

    
    cout << "\nDelete a booking with two children:\n";

    root = insertBooking(root, createBooking(1002, "Team B"));
    root = insertBooking(root, createBooking(1001, "Team A"));
    root = insertBooking(root, createBooking(1004, "Team D"));
    root = insertBooking(root, createBooking(1003, "Team C"));
    root = insertBooking(root, createBooking(1005, "Team E"));

    root = deleteBooking(root, 1002);

    if (searchBooking(root, 1002) == nullptr) {
        cout << "Booking deleted.\n";
    }

    cout << "\nBookings after deletion:\n";
    inorderTraversal(root);

    clearTree(root);
    root = nullptr;

    cout << "\n\nTest finished.\n";

    return 0;
}
