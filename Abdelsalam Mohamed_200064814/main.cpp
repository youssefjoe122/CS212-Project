#include <iostream>
#include <string>
using namespace std;

#include "Booking.h"
#include "Queue.h"
#include "LinkedList.h"
#include "BST.h"
#include "Stack.h"
#include "Sorting.h"

string timeSlots[SLOT_COUNT] = {
    "2:00 - 3:00",
    "3:00 - 4:00",
    "4:00 - 5:00",
    "5:00 - 6:00"
};

Session* head = nullptr;
Booking* root = nullptr;
CancellationNode* top = nullptr;

int nextCourtID = 1;
int nextBookingID = 1001;
int nextRequestID = 1;

int readInt(string message) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value) {
            cin.ignore(10000, '\n');
            return value;
        }

        if (cin.eof()) {
            return 0;
        }

        cout << "Please enter a valid number.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

string readText(string message) {
    string value;

    do {
        cout << message;

        if (!getline(cin, value)) {
            return "";
        }

        if (value.find_first_not_of(" \t") == string::npos) {
            cout << "This field cannot be empty.\n";
        }
    } while (value.find_first_not_of(" \t") == string::npos);

    return value;
}

void addCourt() {
    string name = readText("\nEnter Court Name: ");

    if (name.empty()) {
        return;
    }

    int id = nextCourtID++;

    for (int i = 0; i < SLOT_COUNT; i++) {
        addSession(id, name, i);
    }

    cout << "\nCourt added successfully. Court ID: " << id << "\n";
}

void removeCourt() {
    int courtID = readInt("\nEnter Court ID to remove: ");

    for (int i = 0; i < SLOT_COUNT; i++) {
        Session* session = findSession(courtID, i);

        if (session == nullptr) {
            cout << "\nCourt not found.\n";
            return;
        }

        if (session->isBooked || !queueIsEmpty(session)) {
            cout << "\nThis court has bookings or waiting teams. It cannot be removed.\n";
            return;
        }
    }

    for (int i = 0; i < SLOT_COUNT; i++) {
        deleteSession(courtID, i);
    }

    cout << "\nCourt removed successfully.\n";
}

void promoteWaitingTeam(Session* session) {
    WaitNode* waitingTeam = dequeue(session);

    if (waitingTeam != nullptr) {
        cout << "The next team in the waiting list has been moved to this session.\n";
        makeBookingRecord(waitingTeam->teamName, session);
        delete waitingTeam;
    }
}

void makeBooking() {
    int courtID = readInt("\nEnter Court ID: ");
    int slot = readInt("Enter Slot Number (1-4): ");

    if (slot < 1 || slot > SLOT_COUNT) {
        cout << "\nInvalid slot number.\n";
        return;
    }

    Session* session = findSession(courtID, slot - 1);

    if (session == nullptr) {
        cout << "\nCourt or session not found.\n";
        return;
    }

    string teamName = readText("Enter Team Name: ");

    if (teamName.empty()) {
        return;
    }

    if (session->isBooked) {
        cout << "\nThis session is already booked.\n";
        enqueue(session, teamName);
        return;
    }

    makeBookingRecord(teamName, session);
}

void cancelBooking() {
    int id = readInt("\nEnter Booking ID: ");
    Booking* booking = searchBooking(root, id);

    if (booking == nullptr) {
        cout << "\nBooking not found.\n";
        return;
    }

    Session* session = findSession(booking->courtID, booking->slotNumber);

    if (session == nullptr) {
        cout << "\nThe session linked to this booking was not found.\n";
        return;
    }

    pushCancellation(booking);
    root = deleteBooking(root, id);

    session->isBooked = false;
    session->bookingID = -1;

    cout << "\nBooking cancelled successfully.\n";
    promoteWaitingTeam(session);
}

void findBooking() {
    int id = readInt("\nEnter Booking ID: ");
    Booking* result = searchBooking(root, id);

    if (result == nullptr) {
        cout << "\nBooking not found.\n";
        return;
    }

    cout << "\nBooking Found";
    cout << "\nBooking ID: " << result->bookingID;
    cout << "\nTeam: " << result->teamName;
    cout << "\nCourt: " << result->courtName;
    cout << "\nTime: " << timeSlots[result->slotNumber] << "\n";
}

void updateBooking() {
    int id = readInt("\nEnter Booking ID to update: ");
    Booking* booking = searchBooking(root, id);

    if (booking == nullptr) {
        cout << "\nBooking not found.\n";
        return;
    }

    cout << "\nCurrent Team: " << booking->teamName;
    cout << "\n1. Update Team Name";
    cout << "\n2. Change Court and Time";

    int choice = readInt("\nChoose an option: ");

    if (choice == 1) {
        string newName = readText("Enter the new team name: ");

        if (newName.empty()) {
            return;
        }

        booking->teamName = newName;
        cout << "\nBooking updated successfully.\n";
        return;
    }

    if (choice != 2) {
        cout << "\nInvalid choice.\n";
        return;
    }

    int newCourtID = readInt("Enter New Court ID: ");
    int newSlot = readInt("Enter New Slot Number (1-4): ");

    if (newSlot < 1 || newSlot > SLOT_COUNT) {
        cout << "\nInvalid slot number.\n";
        return;
    }

    Session* newSession = findSession(newCourtID, newSlot - 1);

    if (newSession == nullptr) {
        cout << "\nNew session was not found.\n";
        return;
    }

    Session* oldSession = findSession(booking->courtID, booking->slotNumber);

    if (oldSession == nullptr) {
        cout << "\nThe current session was not found. Booking was not changed.\n";
        return;
    }

    if (newSession != oldSession &&
        (newSession->isBooked || !queueIsEmpty(newSession))) {
        cout << "\nThe selected session is booked or has waiting teams.\n";
        return;
    }

    if (newSession != oldSession) {
        oldSession->isBooked = false;
        oldSession->bookingID = -1;
        promoteWaitingTeam(oldSession);

        newSession->isBooked = true;
        newSession->bookingID = booking->bookingID;
        booking->courtID = newSession->courtID;
        booking->courtName = newSession->courtName;
        booking->slotNumber = newSession->slotNumber;
    }

    cout << "\nBooking updated successfully.\n";
}

void displayAllBookings() {
    if (root == nullptr) {
        cout << "\nNo bookings available.\n";
        return;
    }

    cout << "\n1. Inorder Traversal";
    cout << "\n2. Preorder Traversal";

    int choice = readInt("\nChoose traversal: ");

    if (choice == 1) {
        inorderTraversal(root);
    } else if (choice == 2) {
        preorderTraversal(root);
    } else {
        cout << "\nInvalid choice.\n";
    }

    cout << "\n";
}

void displayWaitingList() {
    int courtID = readInt("\nEnter Court ID: ");
    int slot = readInt("Enter Slot Number (1-4): ");

    if (slot < 1 || slot > SLOT_COUNT) {
        cout << "\nInvalid slot number.\n";
        return;
    }

    Session* session = findSession(courtID, slot - 1);

    if (session == nullptr) {
        cout << "\nSession not found.\n";
        return;
    }

    if (queueIsEmpty(session)) {
        cout << "\nNo teams are waiting for this session.\n";
        return;
    }

    cout << "\nWaiting Teams: " << queueSize(session) << "\n";

    WaitNode* first = queueFront(session);
    cout << "Next Team: " << first->teamName << "\n";

    WaitNode* temp = session->front;

    while (temp != nullptr) {
        cout << "Request ID: " << temp->requestID;
        cout << " | Team: " << temp->teamName << "\n";
        temp = temp->next;
    }
}

void displaySystemStatistics() {
    int waitingCount = 0;
    Session* temp = head;

    while (temp != nullptr) {
        waitingCount += queueSize(temp);
        temp = temp->next;
    }

    cout << "\n========== SYSTEM STATISTICS ==========\n";
    cout << "Courts: " << countCourts() << "\n";
    cout << "Court Sessions (Linked List): " << countSessions() << "\n";
    cout << "Active Bookings (BST): " << bookingCount(root) << "\n";
    cout << "Waiting Teams (Queue): " << waitingCount << "\n";
    cout << "Cancellation Records (Stack): " << stackSize() << "\n";

    cout << "Linked List: " << (head == nullptr ? "Empty" : "Not empty") << "\n";
    cout << "BST: " << (root == nullptr ? "Empty" : "Not empty") << "\n";
    cout << "Stack: " << (stackIsEmpty() ? "Empty" : "Not empty") << "\n";

    if (waitingCount == 0) {
        cout << "All waiting queues are empty.\n";
    } else {
        cout << "At least one waiting queue has teams.\n";
    }
}

void clearQueue(Session* session) {
    while (session->front != nullptr) {
        WaitNode* temp = dequeue(session);
        delete temp;
    }
}

void clearSessions() {
    while (head != nullptr) {
        Session* temp = head;
        head = head->next;
        clearQueue(temp);
        delete temp;
    }
}

void clearBookings(Booking* node) {
    if (node == nullptr) {
        return;
    }

    clearBookings(node->left);
    clearBookings(node->right);
    delete node;
}

void clearStack() {
    while (top != nullptr) {
        CancellationNode* temp = top;
        top = top->next;
        delete temp;
    }
}

int main() {
    int choice;

    do {
        cout << "\n====================================";
        cout << "\n       SPORTS FACILITY BOOKING";
        cout << "\n====================================";
        cout << "\n1. Add New Court";
        cout << "\n2. Remove Court";
        cout << "\n3. Display Court Schedule";
        cout << "\n4. Make a Booking";
        cout << "\n5. Cancel a Booking";
        cout << "\n6. Search for a Booking";
        cout << "\n7. Update a Booking";
        cout << "\n8. Display All Bookings";
        cout << "\n9. Display Waiting List";
        cout << "\n10. Display Cancellation History";
        cout << "\n11. Remove Latest Cancellation Record";
        cout << "\n12. Display Sorted Bookings";
        cout << "\n13. Display System Statistics";
        cout << "\n0. Exit";

        choice = readInt("\n\nEnter your choice: ");

        switch (choice) {
        case 1:
            addCourt();
            break;
        case 2:
            removeCourt();
            break;
        case 3:
            displaySessions();
            break;
        case 4:
            makeBooking();
            break;
        case 5:
            cancelBooking();
            break;
        case 6:
            findBooking();
            break;
        case 7:
            updateBooking();
            break;
        case 8:
            displayAllBookings();
            break;
        case 9:
            displayWaitingList();
            break;
        case 10:
            displayCancellations();
            break;
        case 11:
            popCancellation();
            break;
        case 12:
            displaySortedBookings();
            break;
        case 13:
            displaySystemStatistics();
            break;
        case 0:
            cout << "\nThank you for using the system.\n";
            break;
        default:
            cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 0);

    clearSessions();
    clearBookings(root);
    clearStack();

    return 0;
}
