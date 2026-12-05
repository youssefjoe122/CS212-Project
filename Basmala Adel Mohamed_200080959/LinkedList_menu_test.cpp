#include <iostream>
#include <string>
#include <cstdlib>
#include "LinkedList.h"
using namespace std;

string timeSlots[SLOT_COUNT] = {
    "2:00 PM - 3:00 PM",
    "3:00 PM - 4:00 PM",
    "4:00 PM - 5:00 PM",
    "5:00 PM - 6:00 PM"
};

Session* head = nullptr;
int nextCourtID = 1;

// ---------------- input helpers ----------------

// reads a whole number between low and high, repeats until it is valid
int readInt(string message, int low, int high) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value) {
            while (cin.peek() == ' ') {
                cin.get();
            }

            if (cin.peek() == '\n') {
                cin.ignore(10000, '\n');

                if (value >= low && value <= high) {
                    return value;
                }

                cout << "The number must be between " << low << " and " << high << ".\n";
                continue;
            }
        }

        if (cin.eof()) {
            exit(0);
        }

        cout << "Please enter a valid number.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

string readText(string message) {
    string value;

    while (true) {
        cout << message;

        if (!getline(cin, value)) {
            exit(0);
        }

        // remove spaces from the start and the end
        int a = 0;
        int b = (int)value.size() - 1;

        while (a <= b && value[a] == ' ') {
            a++;
        }
        while (b >= a && value[b] == ' ') {
            b--;
        }

        value = value.substr(a, b - a + 1);

        if (value.empty()) {
            cout << "This field cannot be empty.\n";
        } else if (value.size() > 25) {
            cout << "Maximum length is 25 characters.\n";
        } else {
            return value;
        }
    }
}

string toLower(string s) {
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32;
        }
    }
    return s;
}

// ---------------- Linked List ----------------

// adds one session at the end of the list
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

// searches for the session of a court and a slot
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

bool courtNameExists(string name) {
    Session* temp = head;

    while (temp != nullptr) {
        if (toLower(temp->courtName) == toLower(name)) {
            return true;
        }

        temp = temp->next;
    }

    return false;
}

// deletes one session (only if it is free and nobody is waiting for it)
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

    if (courtNameExists(name)) {
        cout << "\nA court with this name already exists.\n";
        return;
    }

    int id = nextCourtID++;

    for (int i = 0; i < SLOT_COUNT; i++) {
        addSession(id, name, i);
    }

    cout << "\nCourt added successfully. Court ID: " << id << "\n";
}

void removeCourt() {
    int courtID = readInt("\nEnter Court ID to remove: ", 1, 9999);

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

// frees all the sessions of the list
void clearSessions() {
    while (head != nullptr) {
        Session* temp = head;
        head = head->next;
        clearQueue(temp);
        delete temp;
    }
}

// ---------------- simple helpers for testing only ----------------

// in the full project this function belongs to the Queue part
void clearQueue(Session* session) {
    while (session->front != nullptr) {
        WaitNode* temp = session->front;
        session->front = session->front->next;
        delete temp;
    }
    session->rear = nullptr;
}

int testBookingID = 1001;
int testRequestID = 1;

// pretends that a team booked (or freed) a session
void toggleBooked() {
    int courtID = readInt("\nEnter Court ID: ", 1, 9999);
    int slot = readInt("Enter Slot Number (1-4): ", 1, SLOT_COUNT);

    Session* session = findSession(courtID, slot - 1);

    if (session == nullptr) {
        cout << "\nSession not found.\n";
        return;
    }

    if (session->isBooked) {
        session->isBooked = false;
        session->bookingID = -1;
        cout << "\nSession is now AVAILABLE.\n";
    } else {
        session->isBooked = true;
        session->bookingID = testBookingID++;
        cout << "\nSession is now BOOKED. Booking ID: " << session->bookingID << "\n";
    }
}

// pretends that a team is waiting for a session
void addWaitingTeam() {
    int courtID = readInt("\nEnter Court ID: ", 1, 9999);
    int slot = readInt("Enter Slot Number (1-4): ", 1, SLOT_COUNT);

    Session* session = findSession(courtID, slot - 1);

    if (session == nullptr) {
        cout << "\nSession not found.\n";
        return;
    }

    WaitNode* newNode = new WaitNode;
    newNode->requestID = testRequestID++;
    newNode->teamName = readText("Enter Team Name: ");
    newNode->next = nullptr;

    if (session->rear == nullptr) {
        session->front = newNode;
        session->rear = newNode;
    } else {
        session->rear->next = newNode;
        session->rear = newNode;
    }

    cout << "\nWaiting team added. Request ID: " << newNode->requestID << "\n";
}

void findSessionMenu() {
    int courtID = readInt("\nEnter Court ID: ", 1, 9999);
    int slot = readInt("Enter Slot Number (1-4): ", 1, SLOT_COUNT);

    Session* session = findSession(courtID, slot - 1);

    if (session == nullptr) {
        cout << "\nSession not found.\n";
        return;
    }

    cout << "\nSession Found";
    cout << "\nCourt: " << session->courtName << " (ID " << session->courtID << ")";
    cout << "\nTime: " << timeSlots[session->slotNumber];
    cout << "\nStatus: " << (session->isBooked ? "BOOKED" : "AVAILABLE") << "\n";
}

void startNewTestCase() {
    clearSessions();
    nextCourtID = 1;
    testBookingID = 1001;
    testRequestID = 1;
    cout << "\nNew test case started. The list is empty now.\n";
}

int main() {
    int choice;

    cout << "SPORTS FACILITY BOOKING - LINKED LIST (COURT SCHEDULE)\n";

    do {
        cout << "\n========== LINKED LIST MENU ==========";
        cout << "\n1. Add a court (creates 4 sessions)";
        cout << "\n2. Remove a court";
        cout << "\n3. Display court schedule";
        cout << "\n4. Find a session";
        cout << "\n5. Book / free a session (test helper)";
        cout << "\n6. Add a waiting team (test helper)";
        cout << "\n7. Start a new test case";
        cout << "\n0. Exit";

        choice = readInt("\nEnter your choice: ", 0, 7);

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
            findSessionMenu();
            break;
        case 5:
            toggleBooked();
            break;
        case 6:
            addWaitingTeam();
            break;
        case 7:
            startNewTestCase();
            break;
        case 0:
            cout << "\nProgram ended.\n";
            break;
        }

    } while (choice != 0);

    clearSessions();

    return 0;
}
