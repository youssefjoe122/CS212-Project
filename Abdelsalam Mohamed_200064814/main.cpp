#include <iostream>
#include <string>

using namespace std;

#include "Booking.h"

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

int readInt(string message);

#include "Sorting.h"


int readInt(string message) {
    string line;
    int value;

    while (true) {
        cout << message;

        if (!getline(cin, line)) {
            return 0;
        }

        if (line.empty()) {
            cout << "Please enter a number.\n";
            continue;
        }

        try {
            size_t used = 0;
            value = stoi(line, &used);

            if (used == line.size()) {
                return value;
            }
        }
        catch (...) {
            cout << "Please enter a valid whole number.\n";
            continue;
        }

        cout << "Please enter a valid whole number.\n";
    }
}


string readText(string message) {
    string value;

    while (true) {
        cout << message;

        if (!getline(cin, value)) {
            return "";
        }

        size_t first = value.find_first_not_of(" \t\r");

        if (first == string::npos) {
            cout << "This field cannot be empty.\n";
            continue;
        }

        size_t last = value.find_last_not_of(" \t\r");
        value = value.substr(first, last - first + 1);

        if (value.size() > 25) {
            cout << "Maximum length is 25 characters.\n";
            continue;
        }

        return value;
    }
}


Session* findSession(int courtID, int slot) {
    Session* current = head;

    while (current != nullptr) {
        if (current->courtID == courtID &&
            current->slotNumber == slot) {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}


void addSession(int courtID, string courtName, int slot) {
    Session* node = new Session{
        courtID,
        courtName,
        slot,
        false,
        -1,
        nullptr,
        nullptr,
        nullptr
    };

    if (head == nullptr) {
        head = node;
        return;
    }

    Session* current = head;

    while (current->next != nullptr) {
        current = current->next;
    }

    current->next = node;
}


bool queueIsEmpty(Session* session) {
    return session == nullptr || session->front == nullptr;
}


void enqueue(Session* session, string teamName) {
    if (session == nullptr) {
        return;
    }

    WaitNode* node = new WaitNode{
        nextRequestID++,
        teamName,
        nullptr
    };

    if (session->rear == nullptr) {
        session->front = node;
        session->rear = node;
    }
    else {
        session->rear->next = node;
        session->rear = node;
    }

    cout << "Team added to waiting list. Request ID: "
         << node->requestID << "\n";
}


WaitNode* dequeue(Session* session) {
    if (queueIsEmpty(session)) {
        return nullptr;
    }

    WaitNode* node = session->front;
    session->front = node->next;

    if (session->front == nullptr) {
        session->rear = nullptr;
    }

    node->next = nullptr;

    return node;
}


int queueSize(Session* session) {
    int count = 0;

    if (session == nullptr) {
        return count;
    }

    WaitNode* current = session->front;

    while (current != nullptr) {
        count++;
        current = current->next;
    }

    return count;
}


Booking* searchBooking(Booking* node, int id) {
    if (node == nullptr || node->bookingID == id) {
        return node;
    }

    if (id < node->bookingID) {
        return searchBooking(node->left, id);
    }

    return searchBooking(node->right, id);
}


Booking* insertBooking(Booking* node, Booking* booking) {
    if (node == nullptr) {
        return booking;
    }

    if (booking->bookingID < node->bookingID) {
        node->left = insertBooking(node->left, booking);
    }
    else if (booking->bookingID > node->bookingID) {
        node->right = insertBooking(node->right, booking);
    }
    else {
        delete booking;
    }

    return node;
}


Booking* minimumBooking(Booking* node) {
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
    }
    else if (id > node->bookingID) {
        node->right = deleteBooking(node->right, id);
    }
    else {
        if (node->left == nullptr) {
            Booking* right = node->right;
            delete node;
            return right;
        }

        if (node->right == nullptr) {
            Booking* left = node->left;
            delete node;
            return left;
        }

        Booking* next = minimumBooking(node->right);

        node->bookingID = next->bookingID;
        node->teamName = next->teamName;
        node->courtID = next->courtID;
        node->courtName = next->courtName;
        node->slotNumber = next->slotNumber;

        node->right = deleteBooking(node->right, next->bookingID);
    }

    return node;
}


void showBooking(Booking* booking) {
    cout << "Booking ID: " << booking->bookingID
         << " | Team: " << booking->teamName
         << " | Court: " << booking->courtName
         << " | Time: " << timeSlots[booking->slotNumber] << "\n";
}


void inorderTraversal(Booking* node) {
    if (node == nullptr) {
        return;
    }

    inorderTraversal(node->left);
    showBooking(node);
    inorderTraversal(node->right);
}


void preorderTraversal(Booking* node) {
    if (node == nullptr) {
        return;
    }

    showBooking(node);
    preorderTraversal(node->left);
    preorderTraversal(node->right);
}


void pushCancellation(Booking* booking) {
    CancellationNode* node = new CancellationNode{
        booking->bookingID,
        booking->teamName,
        booking->courtName,
        timeSlots[booking->slotNumber],
        top
    };

    top = node;
}


bool stackIsEmpty() {
    return top == nullptr;
}


int stackSize() {
    int count = 0;
    CancellationNode* current = top;

    while (current != nullptr) {
        count++;
        current = current->next;
    }

    return count;
}


void displayCancellations() {
    if (stackIsEmpty()) {
        cout << "No cancellation history.\n";
        return;
    }

    cout << "Cancellation records: " << stackSize() << "\n";

    CancellationNode* current = top;

    while (current != nullptr) {
        cout << "Booking ID: " << current->bookingID
             << " | Team: " << current->teamName
             << " | Court: " << current->courtName
             << " | Time: " << current->time << "\n";

        current = current->next;
    }
}


void popCancellation() {
    if (stackIsEmpty()) {
        cout << "Cancellation history is empty.\n";
        return;
    }

    CancellationNode* node = top;
    top = top->next;

    cout << "Removed cancellation record for Booking ID: "
         << node->bookingID << "\n";

    delete node;
}


void makeBookingRecord(string teamName, Session* session) {
    Booking* booking = new Booking{
        nextBookingID++,
        teamName,
        session->courtID,
        session->courtName,
        session->slotNumber,
        nullptr,
        nullptr
    };

    root = insertBooking(root, booking);

    session->isBooked = true;
    session->bookingID = booking->bookingID;

    cout << "Booking completed. Booking ID: "
         << booking->bookingID << "\n";
}


void promoteWaitingTeam(Session* session) {
    WaitNode* waiting = dequeue(session);

    if (waiting == nullptr) {
        return;
    }

    cout << "Promoting the next waiting team: "
         << waiting->teamName << "\n";

    makeBookingRecord(waiting->teamName, session);

    delete waiting;
}


void addCourt() {
    string name = readText("Enter Court Name: ");

    if (name.empty()) {
        return;
    }

    int id = nextCourtID++;

    for (int slot = 0; slot < SLOT_COUNT; slot++) {
        addSession(id, name, slot);
    }

    cout << "Court added successfully. Court ID: " << id << "\n";
}


void removeCourt() {
    int id = readInt("Enter Court ID to remove: ");

    for (int slot = 0; slot < SLOT_COUNT; slot++) {
        Session* session = findSession(id, slot);

        if (session == nullptr) {
            cout << "Court not found.\n";
            return;
        }

        if (session->isBooked || !queueIsEmpty(session)) {
            cout << "Court has a booking or waiting teams "
                 << "and cannot be removed.\n";
            return;
        }
    }

    for (int slot = 0; slot < SLOT_COUNT; slot++) {
        Session* current = head;
        Session* previous = nullptr;

        while (current != nullptr &&
               !(current->courtID == id && current->slotNumber == slot)) {
            previous = current;
            current = current->next;
        }

        if (current != nullptr) {
            if (previous == nullptr) {
                head = current->next;
            }
            else {
                previous->next = current->next;
            }

            delete current;
        }
    }

    cout << "Court removed successfully.\n";
}


void displaySessions() {
    if (head == nullptr) {
        cout << "No courts available.\n";
        return;
    }

    Session* current = head;

    while (current != nullptr) {
        cout << "Court " << current->courtID
             << " - " << current->courtName
             << " | " << timeSlots[current->slotNumber] << " | ";

        if (current->isBooked) {
            cout << "BOOKED (ID " << current->bookingID << ")";
        }
        else {
            cout << "AVAILABLE";
        }

        cout << " | Waiting: " << queueSize(current) << "\n";

        current = current->next;
    }
}


void makeBooking() {
    int courtID = readInt("Enter Court ID: ");
    int slot = readInt("Enter Slot Number (1-4): ");

    if (slot < 1 || slot > SLOT_COUNT) {
        cout << "Invalid slot number.\n";
        return;
    }

    Session* session = findSession(courtID, slot - 1);

    if (session == nullptr) {
        cout << "Court or session not found.\n";
        return;
    }

    string team = readText("Enter Team Name: ");

    if (team.empty()) {
        return;
    }

    if (session->isBooked) {
        enqueue(session, team);
    }
    else {
        makeBookingRecord(team, session);
    }
}


void cancelBooking() {
    int id = readInt("Enter Booking ID: ");
    Booking* booking = searchBooking(root, id);

    if (booking == nullptr) {
        cout << "Booking not found.\n";
        return;
    }

    Session* session = findSession(booking->courtID, booking->slotNumber);

    if (session == nullptr ||
        !session->isBooked ||
        session->bookingID != id) {
        cout << "Booking session could not be verified.\n";
        return;
    }

    pushCancellation(booking);
    root = deleteBooking(root, id);

    session->isBooked = false;
    session->bookingID = -1;

    cout << "Booking cancelled successfully.\n";

    promoteWaitingTeam(session);
}


void findBooking() {
    int id = readInt("Enter Booking ID: ");
    Booking* booking = searchBooking(root, id);

    if (booking == nullptr) {
        cout << "Booking not found.\n";
    }
    else {
        showBooking(booking);
    }
}


void updateBooking() {
    int id = readInt("Enter Booking ID to update: ");
    Booking* booking = searchBooking(root, id);

    if (booking == nullptr) {
        cout << "Booking not found.\n";
        return;
    }

    cout << "1. Update Team Name\n";
    cout << "2. Change Court and Time\n";

    int choice = readInt("Choose an option: ");

    if (choice == 1) {
        string name = readText("Enter new team name: ");

        if (!name.empty()) {
            booking->teamName = name;
            cout << "Booking updated.\n";
        }

        return;
    }

    if (choice != 2) {
        cout << "Invalid choice.\n";
        return;
    }

    int courtID = readInt("Enter New Court ID: ");
    int slot = readInt("Enter New Slot Number (1-4): ");

    if (slot < 1 || slot > SLOT_COUNT) {
        cout << "Invalid slot number.\n";
        return;
    }

    Session* oldSession = findSession(booking->courtID, booking->slotNumber);
    Session* newSession = findSession(courtID, slot - 1);

    if (oldSession == nullptr || newSession == nullptr) {
        cout << "Session not found. Booking was not changed.\n";
        return;
    }

    if (newSession != oldSession &&
        (newSession->isBooked || !queueIsEmpty(newSession))) {
        cout << "The selected session is booked or has waiting teams.\n";
        return;
    }

    if (newSession != oldSession) {
        oldSession->isBooked = false;
        oldSession->bookingID = -1;

        promoteWaitingTeam(oldSession);

        newSession->isBooked = true;
        newSession->bookingID = id;

        booking->courtID = newSession->courtID;
        booking->courtName = newSession->courtName;
        booking->slotNumber = newSession->slotNumber;
    }

    cout << "Booking updated successfully.\n";
}


void displayAllBookings() {
    if (root == nullptr) {
        cout << "No bookings available.\n";
        return;
    }

    cout << "1. Inorder Traversal\n";
    cout << "2. Preorder Traversal\n";

    int choice = readInt("Choose traversal: ");

    if (choice == 1) {
        inorderTraversal(root);
    }
    else if (choice == 2) {
        preorderTraversal(root);
    }
    else {
        cout << "Invalid choice.\n";
    }
}


void displayWaitingList() {
    int courtID = readInt("Enter Court ID: ");
    int slot = readInt("Enter Slot Number (1-4): ");

    if (slot < 1 || slot > SLOT_COUNT) {
        cout << "Invalid slot number.\n";
        return;
    }

    Session* session = findSession(courtID, slot - 1);

    if (session == nullptr) {
        cout << "Session not found.\n";
        return;
    }

    if (queueIsEmpty(session)) {
        cout << "Waiting list is empty.\n";
        return;
    }

    cout << "Waiting teams: " << queueSize(session) << "\n";
    cout << "Next team: " << session->front->teamName << "\n";

    WaitNode* current = session->front;

    while (current != nullptr) {
        cout << "Request ID: " << current->requestID
             << " | Team: " << current->teamName << "\n";

        current = current->next;
    }
}


void displaySystemStatistics() {
    int courts = 0;
    int sessions = 0;
    int waiting = 0;
    int lastCourt = -1;

    Session* current = head;

    while (current != nullptr) {
        sessions++;
        waiting += queueSize(current);

        if (current->courtID != lastCourt) {
            courts++;
            lastCourt = current->courtID;
        }

        current = current->next;
    }

    cout << "Courts: " << courts << "\n";
    cout << "Sessions: " << sessions << "\n";
    cout << "Active bookings: " << countBookings(root) << "\n";
    cout << "Waiting teams: " << waiting << "\n";
    cout << "Cancellation records: " << stackSize() << "\n";
}


void clearQueue(Session* session) {
    WaitNode* node = dequeue(session);

    while (node != nullptr) {
        delete node;
        node = dequeue(session);
    }
}


void clearSessions() {
    while (head != nullptr) {
        Session* node = head;
        head = head->next;

        clearQueue(node);

        delete node;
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
        CancellationNode* node = top;
        top = top->next;

        delete node;
    }
}


int main() {
    int choice;

    do {
        cout << "\n====================================\n";
        cout << "       SPORTS FACILITY BOOKING\n";
        cout << "====================================\n";

        cout << "1. Add New Court\n";
        cout << "2. Remove Court\n";
        cout << "3. Display Court Schedule\n";
        cout << "4. Make a Booking\n";
        cout << "5. Cancel a Booking\n";
        cout << "6. Search for a Booking\n";
        cout << "7. Update a Booking\n";
        cout << "8. Display All Bookings\n";
        cout << "9. Display Waiting List\n";
        cout << "10. Display Cancellation History\n";
        cout << "11. Remove Latest Cancellation Record\n";
        cout << "12. Display Sorted Bookings\n";
        cout << "13. Display System Statistics\n";
        cout << "0. Exit\n";

        choice = readInt("Enter your choice: ");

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
                cout << "Thank you for using the system.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    clearSessions();
    clearBookings(root);
    clearStack();

    return 0;
}
