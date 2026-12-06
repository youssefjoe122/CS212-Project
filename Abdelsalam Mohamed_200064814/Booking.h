#ifndef BOOKING_H
#define BOOKING_H

#include <iostream>
#include <string>
using namespace std;

const int SLOT_COUNT = 4;

extern string timeSlots[SLOT_COUNT];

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

extern Session* head;
extern Booking* root;
extern CancellationNode* top;

extern int nextCourtID;
extern int nextBookingID;
extern int nextRequestID;

int readInt(string message);
string readText(string message);

#endif
