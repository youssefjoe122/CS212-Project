#ifndef QUEUE_H
#define QUEUE_H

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


extern int nextRequestID;


void initializeSession(Session* session, int courtID, int slotNumber);
void enqueue(Session* session, string teamName);
WaitNode* dequeue(Session* session);
WaitNode* queueFront(Session* session);
bool queueIsEmpty(Session* session);
int queueSize(Session* session);
void displayWaitingList(Session* session);
void clearQueue(Session* session);

#endif
