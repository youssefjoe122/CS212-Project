#include <iostream>
#include <string>
using namespace std;

struct CancellationNode {
    int bookingID;
    string teamName;
    string courtName;
    string time;
    CancellationNode* next;
};

CancellationNode* top = nullptr;

void pushCancellation(int bookingID, string teamName, string courtName, string time) {
    CancellationNode* newNode = new CancellationNode;

    newNode->bookingID = bookingID;
    newNode->teamName = teamName;
    newNode->courtName = courtName;
    newNode->time = time;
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

void clearStack() {
    while (top != nullptr) {
        CancellationNode* temp = top;
        top = top->next;
        delete temp;
    }
}

int main() {
    pushCancellation(1001, "Tigers", "Main Court", "2:00 - 3:00");
    pushCancellation(1002, "Eagles", "Court B", "3:00 - 4:00");
    pushCancellation(1003, "Falcons", "Court C", "4:00 - 5:00");

    cout << "--- Displaying Cancellation History ---\n";
    displayCancellations();

    cout << "\n--- Removing Latest Cancellation ---\n";
    popCancellation();

    cout << "\n--- Displaying History After Pop ---\n";
    displayCancellations();

    clearStack();
    return 0;
}
