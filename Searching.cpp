#include <iostream>
#include <string>
#include <ctime>
using namespace std;

const string STUDENT_NAME = "Mamoona Jawaria";
const string ROLL_NUMBER = "F24-0618";

struct Request {
    int id;
    string studentName;
    string service;
    int priority;
};

// Linear Search
int linearSearch(Request arr[], int n, int key, int &comparisons) {

    comparisons = 0;

    for (int i = 0; i < n; i++) {

        comparisons++;

        cout << "Checking ID: " << arr[i].id << endl;

        if (arr[i].id == key) {
            return i;
        }
    }

    return -1;
}

// Sort array using Bubble Sort
void bubbleSort(Request arr[], int n) {

    for (int i = 0; i < n - 1; i++) {

        for (int j = 0; j < n - i - 1; j++) {

            if (arr[j].id > arr[j + 1].id) {

                Request temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Binary Search
int binarySearch(Request arr[], int n, int key, int &comparisons) {

    int low = 0;
    int high = n - 1;

    comparisons = 0;

    while (low <= high) {

        int mid = low + (high - low) / 2;

        cout << "\nLow = " << low
             << " | Mid = " << mid
             << " | High = " << high << endl;

        comparisons++;

        cout << "Checking ID: " << arr[mid].id << endl;

        if (arr[mid].id == key) {
            return mid;
        }

        else if (key < arr[mid].id) {
            high = mid - 1;
        }

        else {
            low = mid + 1;
        }
    }

    return -1;
}

int main() {

    time_t now = time(0);

    cout << "====================================\n";
    cout << " UNIVERSITY LIBRARY REQUEST SYSTEM\n";
    cout << "====================================\n";

    cout << "Student Name: " << STUDENT_NAME << endl;
    cout << "Roll Number: " << ROLL_NUMBER << endl;
    cout << "Assignment: 3 - Part 4\n";
    cout << "Date and Time: " << ctime(&now);

    const int N = 11;

    Request requests[N] = {
        {1801, " Mamoona Jawaria", "Book Issue", 3},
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

    int keyExisting = 1808;
    int keyMissing = 1800;

    int comparisons;
    int result;

    // PART 1: Linear Search
    cout << "\n========== LINEAR SEARCH ==========\n";

    cout << "\nSearching Existing ID: " << keyExisting << endl;

    result = linearSearch(
        requests, N, keyExisting, comparisons
    );

    if (result != -1)
        cout << "ID Found at index: " << result << endl;
    else
        cout << "ID Not Found\n";

    cout << "Comparisons: " << comparisons << endl;

    cout << "\nSearching Missing ID: " << keyMissing << endl;

    result = linearSearch(
        requests, N, keyMissing, comparisons
    );

    if (result != -1)
        cout << "ID Found at index: " << result << endl;
    else
        cout << "ID Not Found\n";

    cout << "Comparisons: " << comparisons << endl;

    // PART 2: Sort array
    cout << "\n========== SORTING ARRAY ==========\n";

    bubbleSort(requests, N);

    cout << "Sorted IDs: ";

    for (int i = 0; i < N; i++) {
        cout << requests[i].id << " ";
    }

    cout << endl;

    // PART 3: Binary Search
    cout << "\n========== BINARY SEARCH ==========\n";

    cout << "\nSearching Existing ID: " << keyExisting << endl;

    result = binarySearch(
        requests, N, keyExisting, comparisons
    );

    if (result != -1)
        cout << "ID Found at index: " << result << endl;
    else
        cout << "ID Not Found\n";

    cout << "Comparisons: " << comparisons << endl;

    cout << "\nSearching Missing ID: " << keyMissing << endl;

    result = binarySearch(
        requests, N, keyMissing, comparisons
    );

    if (result != -1)
        cout << "ID Found at index: " << result << endl;
    else
        cout << "ID Not Found\n";

    cout << "Comparisons: " << comparisons << endl;

    return 0;
}