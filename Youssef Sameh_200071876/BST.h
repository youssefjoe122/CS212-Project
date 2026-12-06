
#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>
using namespace std;

struct Booking {
    int bookingID;
    string teamName;
    int courtID;
    string courtName;
    int slotNumber;
    Booking* left;
    Booking* right;
};

extern Booking* root;
extern string timeSlots[];

Booking* searchBooking(Booking* node, int id) {
    if (node == nullptr || node->bookingID == id) {
        return node;
    }

    if (id < node->bookingID) {
        return searchBooking(node->left, id);
    }

    return searchBooking(node->right, id);
}

Booking* insertBooking(Booking* node, Booking* newBooking) {
    if (node == nullptr) {
        return newBooking;
    }

    if (newBooking->bookingID < node->bookingID) {
        node->left = insertBooking(node->left, newBooking);
    } else if (newBooking->bookingID > node->bookingID) {
        node->right = insertBooking(node->right, newBooking);
    } else {
        cout << "\nDuplicate booking ID. Booking was not added.\n";
        delete newBooking;
    }

    return node;
}

Booking* findMinimum(Booking* node) {
    while (node != nullptr && node->left != nullptr) {
        node = node->left;
    }

    return node;
}

Booking* deleteBooking(Booking* node, int id) {
    if (node == nullptr) {
        return nullptr;
    }

    if (id < node->bookingID) {
        node->left = deleteBooking(node->left, id);
    } else if (id > node->bookingID) {
        node->right = deleteBooking(node->right, id);
    } else {
        if (node->left == nullptr) {
            Booking* temp = node->right;
            delete node;
            return temp;
        }

        if (node->right == nullptr) {
            Booking* temp = node->left;
            delete node;
            return temp;
        }

        Booking* temp = findMinimum(node->right);

        node->bookingID = temp->bookingID;
        node->teamName = temp->teamName;
        node->courtID = temp->courtID;
        node->courtName = temp->courtName;
        node->slotNumber = temp->slotNumber;

        node->right = deleteBooking(node->right, temp->bookingID);
    }

    return node;
}

void inorderTraversal(Booking* node) {
    if (node == nullptr) {
        return;
    }

    inorderTraversal(node->left);

    cout << "\nBooking ID: " << node->bookingID;
    cout << "\nTeam: " << node->teamName;
    cout << "\nCourt: " << node->courtName;
    cout << "\nTime: " << timeSlots[node->slotNumber];
    cout << "\n------------------------------------";

    inorderTraversal(node->right);
}

void preorderTraversal(Booking* node) {
    if (node == nullptr) {
        return;
    }

    cout << "\nBooking ID: " << node->bookingID;
    cout << " | Team: " << node->teamName;
    cout << " | Court: " << node->courtName;
    cout << " | Time: " << timeSlots[node->slotNumber] << "\n";

    preorderTraversal(node->left);
    preorderTraversal(node->right);
}

#endif

