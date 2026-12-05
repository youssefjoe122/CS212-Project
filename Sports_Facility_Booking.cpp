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
