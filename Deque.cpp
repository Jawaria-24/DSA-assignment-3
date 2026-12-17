#include <iostream>
#include <string>
#include <ctime>
using namespace std;

const string STUDENT_NAME = "YOUR FULL NAME";
const string ROLL_NUMBER = "F24-0618";

struct Request {
    int id;
    string studentName;
    string service;
    int priority;
};

struct Node {
    Request data;
    Node* prev;
    Node* next;

    Node(Request r) {
        data = r;
        prev = nullptr;
        next = nullptr;
    }
};

class Deque {
private:
    Node* front;
    Node* rear;
    int count;

public:
    Deque() {
        front = nullptr;
        rear = nullptr;
        count = 0;
    }

    bool isEmpty() {
        return front == nullptr;
    }

    // Insert at rear
    void insertRear(Request r) {
        Node* newNode = new Node(r);

        if (isEmpty()) {
            front = rear = newNode;
        }
        else {
            rear->next = newNode;
            newNode->prev = rear;
            rear = newNode;
        }

        count++;
        cout << "\nInserted at REAR: " << r.id << endl;
        display();
    }

    // Insert at front
    void insertFront(Request r) {
        Node* newNode = new Node(r);

        if (isEmpty()) {
            front = rear = newNode;
        }
        else {
            newNode->next = front;
            front->prev = newNode;
            front = newNode;
        }

        count++;
        cout << "\nInserted at FRONT: " << r.id << endl;
        display();
    }

    // Delete from rear
    void deleteRear() {
        if (isEmpty()) {
            cout << "\nDeque is empty!\n";
            return;
        }

        Node* temp = rear;

        cout << "\nRemoved from REAR: "
             << temp->data.id << endl;

        if (front == rear) {
            front = rear = nullptr;
        }
        else {
            rear = rear->prev;
            rear->next = nullptr;
        }

        delete temp;
        count--;
        display();
    }

    // Display deque
    void display() {
        cout << "\n----- DEQUE -----\n";

        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }

        Node* current = front;

        cout << "Front -> ";

        while (current != nullptr) {
            cout << "[" << current->data.id
                 << " | Priority: " << current->data.priority
                 << "]";

            if (current->next != nullptr)
                cout << " <-> ";

            current = current->next;
        }

        cout << " <- Rear\n";
        cout << "Total Requests: " << count << endl;
    }

    ~Deque() {
        while (front != nullptr) {
            Node* temp = front;
            front = front->next;
            delete temp;
        }
    }
};

int main() {

    time_t now = time(0);

    cout << "====================================\n";
    cout << " UNIVERSITY LIBRARY REQUEST SYSTEM\n";
    cout << "====================================\n";

    cout << "Student Name: " << STUDENT_NAME << endl;
    cout << "Roll Number: " << ROLL_NUMBER << endl;
    cout << "Assignment: 3 - Part 3\n";
    cout << "Date and Time: " << ctime(&now);

    Deque dq;

    Request requests[11] = {
        {1801, "Jawaria", "Book Issue", 3},
        {1802, "Ali", "Book Return", 1},
        {1803, "Sara", "Book Renewal", 2},
        {1804, "Ahmed", "New Membership", 3},
        {1805, "Ayesha", "Book Issue", 1},
        {1806, "Usman", "Book Return", 2},
        {1807, "Hina", "Book Renewal", 3},
        {1808, "Zain", "New Membership", 1},
        {1809, "Fatima", "Book Issue", 2},
        {1810, "Hamza", "Book Return", 3},
        {1811, "Noor", "Book Renewal", 1}
    };

    cout << "\n===== INSERTING ORIGINAL REQUESTS =====\n";

    // Insert all original requests at rear
    for (int i = 0; i < 11; i++) {
        dq.insertRear(requests[i]);
    }

    // VIP request
    Request vip = {
        1899,
        STUDENT_NAME,
        "VIP Library Request",
        1
    };

    cout << "\n===== INSERTING VIP REQUEST =====\n";

    // Insert VIP at front
    dq.insertFront(vip);

    cout << "\n===== REMOVING LAST ORIGINAL REQUEST =====\n";

    // Remove last original request from rear
    dq.deleteRear();

    cout << "\n===== FINAL DEQUE =====\n";
    dq.display();

    return 0;
}