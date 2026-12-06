
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
#include <string>
using namespace std;

const int SLOT_COUNT = 4;

// Node of the waiting Queue (the Queue part of the project).
// It is declared here because every Session owns a waiting queue.
struct WaitNode {
    int requestID;
    string teamName;
    WaitNode* next;
};

// Node of the Linked List: one time slot of one court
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

// Global data (defined in the .cpp file)
extern string timeSlots[SLOT_COUNT];
extern Session* head;
extern int nextCourtID;

// Input helpers
int readInt(string message, int low, int high);
string readText(string message);
string toLower(string s);

// Linked List functions
void addSession(int courtID, string courtName, int slot);
Session* findSession(int courtID, int slot);
bool courtNameExists(string name);
bool deleteSession(int courtID, int slot);
void displaySessions();
void addCourt();
void removeCourt();
void clearSessions();

// Provided by the Queue part (a simple version is included in the test file)
void clearQueue(Session* session);

#endif
