// Abdallah - Sorting and Testing
#ifndef SORTING_H
#define SORTING_H
// Include after Booking, root, timeSlots and readInt are defined.

int countBookings(Booking* node) {
    if (node == nullptr) {
        return 0;
    }
    return 1 + countBookings(node->left) + countBookings(node->right);
}

void collectBookings(Booking* node, Booking* arr[], int& index) {
    if (node == nullptr) {
        return;
    }
    arr[index] = node;
    index++;
    collectBookings(node->left, arr, index);
    collectBookings(node->right, arr, index);
}

void bubbleSortBookings(Booking* arr[], int n, int choice) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            bool outOfOrder;
            if (choice == 1) {
                outOfOrder = arr[j]->bookingID > arr[j + 1]->bookingID;
            } else {
                outOfOrder = arr[j]->teamName > arr[j + 1]->teamName;
            }
            if (outOfOrder) {
                Booking* temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void displaySortedBookings() {
    int n = countBookings(root);
    if (n == 0) {
        cout << "\nNo bookings available.\n";
        return;
    }
    cout << "\n1. Sort by Booking ID\n2. Sort by Team Name\n";
    int choice = readInt("Choose sorting method: ");
    if (choice != 1 && choice != 2) {
        cout << "\nInvalid sorting choice.\n";
        return;
    }
    Booking** arr = new Booking*[n];
    int index = 0;
    collectBookings(root, arr, index);
    bubbleSortBookings(arr, n, choice);
    cout << "\n========== SORTED BOOKINGS ==========\n";
    cout << "Total bookings: " << n << "\n";
    for (int i = 0; i < n; i++) {
        cout << "Booking ID: " << arr[i]->bookingID
             << " | Team: " << arr[i]->teamName
             << " | Court: " << arr[i]->courtName
             << " | Time: " << timeSlots[arr[i]->slotNumber] << "\n";
    }
    delete[] arr; // Delete the temporary array, not the BST nodes.
}
#endif
