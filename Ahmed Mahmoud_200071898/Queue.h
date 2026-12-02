#include <iostream>
#include <string>
using namespace std;

struct WaitNode {
    int requestID;
    string teamName;
    WaitNode* next;
};

struct Session {
    int courtID;
    int slotNumber;
    WaitNode* front;
    WaitNode* rear;
};

int nextRequestID = 1001;

void initializeSession(Session* session, int courtID, int slotNumber) {
    session->courtID = courtID;
    session->slotNumber = slotNumber;
    session->front = nullptr;
    session->rear = nullptr;
}

void enqueue(Session* session, string teamName) {
    if (session == nullptr) {
        cout << "Session not found.\n";
        return;
    }

    WaitNode* newNode = new WaitNode;
    newNode->requestID = nextRequestID++;
    newNode->teamName = teamName;
    newNode->next = nullptr;

    if (session->rear == nullptr) {
        session->front = newNode;
        session->rear = newNode;
    }
    else {
        session->rear->next = newNode;
        session->rear = newNode;
    }

    cout << "Team added successfully. Request ID: " << newNode->requestID << "\n";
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

void displayWaitingList(Session* session) {
    if (session == nullptr) {
        cout << "Session not found.\n";
        return;
    }

    if (queueIsEmpty(session)) {
        cout << "Waiting list is empty.\n";
        return;
    }

    cout << "\nCourt ID: " << session->courtID
        << " | Slot Number: " << session->slotNumber << "\n";
    cout << "Waiting teams: " << queueSize(session) << "\n";

    WaitNode* first = queueFront(session);
    cout << "Next team: " << first->teamName << "\n";

    WaitNode* temp = session->front;
    while (temp != nullptr) {
        cout << "Request ID: " << temp->requestID
            << " | Team: " << temp->teamName << "\n";
        temp = temp->next;
    }
}

void clearQueue(Session* session) {
    WaitNode* removed = dequeue(session);
    while (removed != nullptr) {
        delete removed;
        removed = dequeue(session);
    }
}

