
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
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


extern string timeSlots[SLOT_COUNT];
extern Session* head;
extern int nextCourtID;


int readInt(string message, int low, int high);
string readText(string message);
string toLower(string s);


void addSession(int courtID, string courtName, int slot);
Session* findSession(int courtID, int slot);
bool courtNameExists(string name);
bool deleteSession(int courtID, int slot);
void displaySessions();
void addCourt();
void removeCourt();
void clearSessions();

 
void clearQueue(Session* session);

#endif
