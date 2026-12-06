#include <iostream>
#include <string>
using namespace std;

const int SLOT_COUNT = 4;

string timeSlots[SLOT_COUNT] = {
    "2:00 - 3:00",
    "3:00 - 4:00",
    "4:00 - 5:00",
    "5:00 - 6:00"
};

struct WaitNode {
    int requestID;
    string teamName;
    WaitNode* next;
};

struct Session {
    int courtID;
    string courtName;
    int slotNumber;
    bool isBooked;
    int bookingID;
    WaitNode* front;
    WaitNode* rear;
    Session* next;
};

struct Booking {
    int bookingID;
    string teamName;
    int courtID;
    string courtName;
    int slotNumber;
    Booking* left;
    Booking* right;
};

struct CancellationNode {
    int bookingID;
    string teamName;
    string courtName;
    string time;
    CancellationNode* next;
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
        getline(cin, value);

        if (value.find_first_not_of(" \t\r\n") == string::npos) {
            cout << "This field cannot be empty.\n";
        }
    } while (value.find_first_not_of(" \t\r\n") == string::npos);

    return value;
}

// Linked List

void addSession(int courtID, string courtName, int slot) {
    Session* newSession = new Session;

    newSession->courtID = courtID;
    newSession->courtName = courtName;
    newSession->slotNumber = slot;
    newSession->isBooked = false;
    newSession->bookingID = -1;
    newSession->front = nullptr;
    newSession->rear = nullptr;
    newSession->next = nullptr;

    if (head == nullptr) {
        head = newSession;
        return;
    }

    Session* temp = head;

    while (temp->next != nullptr) {
        temp = temp->next;
    }

    temp->next = newSession;
}

Session* findSession(int courtID, int slot) {
    Session* temp = head;

    while (temp != nullptr) {
        if (temp->courtID == courtID && temp->slotNumber == slot) {
            return temp;
        }

        temp = temp->next;
    }

    return nullptr;
}

bool deleteSession(int courtID, int slot) {
    Session* temp = head;
    Session* previous = nullptr;

    while (temp != nullptr) {
        if (temp->courtID == courtID && temp->slotNumber == slot) {
            if (temp->isBooked || temp->front != nullptr) {
                return false;
            }

            if (previous == nullptr) {
                head = temp->next;
            } else {
                previous->next = temp->next;
            }

            delete temp;
            return true;
        }

        previous = temp;
        temp = temp->next;
    }

    return false;
}

void displaySessions() {
    if (head == nullptr) {
        cout << "\nNo courts available.\n";
        return;
    }

    Session* temp = head;

    cout << "\n========== COURT SCHEDULE ==========\n";

    while (temp != nullptr) {
        cout << "\nCourt ID: " << temp->courtID;
        cout << "\nCourt Name: " << temp->courtName;
        cout << "\nTime: " << timeSlots[temp->slotNumber];

        if (temp->isBooked) {
            cout << "\nStatus: BOOKED";
            cout << "\nBooking ID: " << temp->bookingID;
        } else {
            cout << "\nStatus: AVAILABLE";
        }

        cout << "\nWaiting Teams: ";

        int count = 0;
        WaitNode* waiting = temp->front;

        while (waiting != nullptr) {
            count++;
            waiting = waiting->next;
        }

        cout << count << "\n------------------------------------\n";
        temp = temp->next;
    }
}

void addCourt() {
    string name = readText("\nEnter Court Name: ");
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

        if (session->isBooked || session->front != nullptr) {
            cout << "\nThis court has bookings or waiting teams. It cannot be removed.\n";
            return;
        }
    }

    for (int i = 0; i < SLOT_COUNT; i++) {
        deleteSession(courtID, i);
    }

    cout << "\nCourt removed successfully.\n";
}

// Queue

void enqueue(Session* session, string teamName) {
    WaitNode* newNode = new WaitNode;

    newNode->requestID = nextRequestID++;
    newNode->teamName = teamName;
    newNode->next = nullptr;

    if (session->rear == nullptr) {
        session->front = newNode;
        session->rear = newNode;
    } else {
        session->rear->next = newNode;
        session->rear = newNode;
    }

    cout << "\nTeam added to the waiting list.";
    cout << "\nRequest ID: " << newNode->requestID << "\n";
}

WaitNode* dequeue(Session* session) {
    if (session == nullptr || session->front == nullptr) {
        return nullptr;
    }

    WaitNode* temp = session->front;
    session->front = session->front->next;

    if (session->front == nullptr) {
        session->rear = nullptr;
    }

    temp->next = nullptr;
    return temp;
}

WaitNode* queueFront(Session* session) {
    if (session == nullptr) {
        return nullptr;
    }

    return session->front;
}

bool queueIsEmpty(Session* session) {
    return session == nullptr || session->front == nullptr;
}

int queueSize(Session* session) {
    int count = 0;

    if (session == nullptr) {
        return count;
    }

    WaitNode* temp = session->front;

    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }

    return count;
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

// BST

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

void makeBookingRecord(string teamName, Session* session) {
    Booking* newBooking = new Booking;

    newBooking->bookingID = nextBookingID++;
    newBooking->teamName = teamName;
    newBooking->courtID = session->courtID;
    newBooking->courtName = session->courtName;
    newBooking->slotNumber = session->slotNumber;
    newBooking->left = nullptr;
    newBooking->right = nullptr;

    root = insertBooking(root, newBooking);

    session->isBooked = true;
    session->bookingID = newBooking->bookingID;

    cout << "\nBooking completed successfully.";
    cout << "\nBooking ID: " << newBooking->bookingID << "\n";
}

// Stack

void promoteWaitingTeam(Session* session) {
    WaitNode* waitingTeam = dequeue(session);

    if (waitingTeam != nullptr) {
        cout << "The next team in the waiting list has been moved to this session.\n";
        makeBookingRecord(waitingTeam->teamName, session);
        delete waitingTeam;
    }
}

void pushCancellation(Booking* booking) {
    CancellationNode* newNode = new CancellationNode;

    newNode->bookingID = booking->bookingID;
    newNode->teamName = booking->teamName;
    newNode->courtName = booking->courtName;
    newNode->time = timeSlots[booking->slotNumber];
    newNode->next = top;

    top = newNode;
}

CancellationNode* peekCancellation() {
    return top;
}

bool stackIsEmpty() {
    return top == nullptr;
}

int stackSize() {
    int count = 0;
    CancellationNode* temp = top;

    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }

    return count;
}

void popCancellation() {
    if (stackIsEmpty()) {
        cout << "\nCancellation history is empty.\n";
        return;
    }

    CancellationNode* temp = top;
    top = top->next;

    cout << "\nRemoved the latest cancellation record for Booking ID: "
         << temp->bookingID << "\n";

    delete temp;
}

void displayCancellations() {
    if (stackIsEmpty()) {
        cout << "\nNo cancellation history.\n";
        return;
    }

    cout << "\nCancellation Records: " << stackSize() << "\n";

    CancellationNode* latest = peekCancellation();
    cout << "Most Recent Cancellation: Booking ID " << latest->bookingID << "\n";

    CancellationNode* temp = top;

    while (temp != nullptr) {
        cout << "\nBooking ID: " << temp->bookingID;
        cout << "\nTeam: " << temp->teamName;
        cout << "\nCourt: " << temp->courtName;
        cout << "\nTime: " << temp->time;
        cout << "\n------------------------------------\n";

        temp = temp->next;
    }
}

// Booking operations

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
        booking->teamName = readText("Enter the new team name: ");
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

    if (newSession != oldSession &&
        (newSession->isBooked || !queueIsEmpty(newSession))) {
        cout << "\nThe selected session is booked or has waiting teams.\n";
        return;
    }

    if (newSession != oldSession) {
        if (oldSession != nullptr) {
            oldSession->isBooked = false;
            oldSession->bookingID = -1;
            promoteWaitingTeam(oldSession);
        }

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

// Memory cleanup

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
