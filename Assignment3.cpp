#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// Student and assignment information
const string STUDENT_NAME = "MAMOONA JAWARIA";
const string ROLL_NUMBER = "F24-0618";

struct BookRequest {
    string id;
    string studentName;
    string bookTitle;
    int priority;
};

// Node of singly linked list
struct Node {
    BookRequest data;
    Node* next;

    Node(BookRequest value) {
        data = value;
        next = nullptr;
    }
};

// Queue implementation
class Queue {
private:
    Node* frontNode;
    Node* rearNode;
    int count;

public:
    Queue() {
        frontNode = nullptr;
        rearNode = nullptr;
        count = 0;
    }

    bool isEmpty() {
        return frontNode == nullptr;
    }

    // Insert at rear
    void enqueue(BookRequest value) {
        Node* newNode = new Node(value);

        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }

        count++;
        cout << "Inserted: " << value.id << endl;
    }

    // Remove from front
    bool dequeue() {
        if (isEmpty()) {
            cout << "Queue is EMPTY! Cannot dequeue.\n";
            return false;
        }

        Node* temp = frontNode;

        cout << "Removed: " << temp->data.id
             << " - " << temp->data.studentName << endl;

        frontNode = frontNode->next;

        if (frontNode == nullptr) {
            rearNode = nullptr;
        }

        delete temp;
        count--;
        return true;
    }

    // Return front record
    BookRequest* front() {
        if (isEmpty())
            return nullptr;

        return &frontNode->data;
    }

    int size() {
        return count;
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }

        Node* temp = frontNode;

        cout << "\nFRONT -> ";

        while (temp != nullptr) {
            cout << "[" << temp->data.id
                 << ", Priority " << temp->data.priority
                 << "] -> ";

            temp = temp->next;
        }

        cout << "NULL\n";
    }
    void showFrontRear() {
        if (isEmpty()) {
            cout << "Front: None\n";
            cout << "Rear: None\n";
        } else {
            cout << "Front Record: "
                 << frontNode->data.id << endl;

            cout << "Rear Record: "
                 << rearNode->data.id << endl;
        }

        cout << "Current Queue Size: " << count << endl;
    }

    ~Queue() {
        while (!isEmpty()) {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
    }
};

// Main program
int main() {

    time_t now = time(0);
    char* dateTime = ctime(&now);

    cout << "========================================\n";
    cout << "     DATA STRUCTURES AND ALGORITHMS\n";
    cout << "              ASSIGNMENT 3\n";
    cout << "========================================\n";

    cout << "Student Name: " << STUDENT_NAME << endl;
    cout << "Roll Number: " << ROLL_NUMBER << endl;
    cout << "Date and Time: " << dateTime;

    cout << "========================================\n";
    cout << "LIBRARY BOOK REQUEST MANAGEMENT\n";
    cout << "========================================\n";

    BookRequest records[11] = {
        {"1801", STUDENT_NAME, "Data Structures", 3},
        {"1802", "Ali Khan", "Operating Systems", 1},
        {"1803", "Sara Ahmed", "Computer Networks", 2},
        {"1804", "Hamza Noor", "Database Systems", 3},
        {"1805", "Ayesha Malik", "Programming in C++", 1},
        {"1806", "Usman Ali", "Information Security", 2},
        {"1807", "Fatima Noor", "Artificial Intelligence", 3},
        {"1808", "Zain Ahmed", "Software Engineering", 1},
        {"1809", "Hira Khan", "Web Development", 2},
        {"1810", "Bilal Shah", "Computer Architecture", 3},
        {"1811", "Maham Ali", "Discrete Mathematics", 1}
    };

    Queue q;

    // PART 1: Insert all 11 records
    cout << "\n--- ENQUEUE OPERATIONS ---\n";

    for (int i = 0; i < 11; i++) {
        q.enqueue(records[i]);
    }

    // Display complete queue
    cout << "\n--- COMPLETE QUEUE ---\n";
    q.display();

    // Remove first three records
    cout << "\n--- DEQUEUE FIRST THREE RECORDS ---\n";

    for (int i = 0; i < 3; i++) {

        cout << "\nDequeue Operation " << i + 1 << endl;

        q.dequeue();

        q.display();
        q.showFrontRear();
    }

    // Remove remaining records to make queue empty
    cout << "\n--- REMOVING REMAINING RECORDS ---\n";

    while (!q.isEmpty()) {
        q.dequeue();
    }

    cout << "\n--- EMPTY QUEUE TEST ---\n";

    q.display();
    q.dequeue();

    cout << "\nProgram completed successfully.\n";

    return 0;
}