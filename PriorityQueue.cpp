#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// Replace these with your own details
const string STUDENT_NAME = "MAMOONA JAWARIA";
const string ROLL_NUMBER = "F24-0618";

struct Request {
    int id;
    string studentName;
    string service;
    int priority;
};

struct Node {
    Request data;
    Node* next;

    Node(Request r) {
        data = r;
        next = nullptr;
    }
};

class PriorityQueue {
private:
    Node* head;
    int count;

public:
    PriorityQueue() {
        head = nullptr;
        count = 0;
    }

    bool isEmpty() {
        return head == nullptr;
    }

    // Insert request according to priority.
    // Equal priorities maintain insertion order.
    void enqueue(Request r) {
        Node* newNode = new Node(r);

        if (head == nullptr ||
            r.priority < head->data.priority) {

            newNode->next = head;
            head = newNode;
        }
        else {
            Node* current = head;

            while (current->next != nullptr &&
                   current->next->data.priority <= r.priority) {

                current = current->next;
            }

            newNode->next = current->next;
            current->next = newNode;
        }

        count++;

        cout << "\nInserted Request: " << r.id << endl;
        display();
    }

    // Remove highest-priority request
    void dequeue() {
        if (isEmpty()) {
            cout << "\nPriority Queue is empty!\n";
            return;
        }

        Node* temp = head;

        cout << "\nServing Request: "
             << temp->data.id
             << " | " << temp->data.service
             << " | Priority: " << temp->data.priority
             << endl;

        head = head->next;
        delete temp;
        count--;
    }

    void display() {
        cout << "\n----- PRIORITY QUEUE -----\n";

        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }

        Node* current = head;

        while (current != nullptr) {
            cout << "ID: " << current->data.id
                 << " | Name: " << current->data.studentName
                 << " | Service: " << current->data.service
                 << " | Priority: " << current->data.priority
                 << endl;

            current = current->next;
        }

        cout << "Total Requests: " << count << endl;
    }

    // Serve all requests in priority order
    void serveAll() {
        cout << "\n===== SERVING ORDER =====\n";

        while (!isEmpty()) {
            dequeue();
        }

        cout << "\nAll requests have been served.\n";
    }

    ~PriorityQueue() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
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
    cout << "Assignment: 3 - Part 2\n";
    cout << "Date and Time: " << ctime(&now);

    PriorityQueue pq;

    // RR = 18, T = 1, U = 8
    // Priority(k) = ((k * (U + 2) + T) % 3) + 1

    Request requests[11] = {
        {1801, "MAMOONA JAWARIA", "Book Issue", 3},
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

    cout << "\n===== INSERTING REQUESTS =====\n";

    for (int i = 0; i < 11; i++) {
        pq.enqueue(requests[i]);
    }

    cout << "\n===== FINAL PRIORITY QUEUE =====\n";
    pq.display();

    pq.serveAll();

    return 0;
}