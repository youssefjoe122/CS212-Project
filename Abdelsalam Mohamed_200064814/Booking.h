#ifndef BOOKING_H
#define BOOKING_H

#include <string>
using namespace std;

const int SLOT_COUNT = 4;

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

#endif
