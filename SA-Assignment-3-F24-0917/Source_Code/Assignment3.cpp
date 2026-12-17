
#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

const string STUDENT_NAME = "Ahmer Ebad Jahangiri";
const string ROLL_NUMBER = "F24-0917";
const int RR = 17;
const int T = 1;
const int U = 7;
const int RECORD_COUNT = 8 + (RR % 5);
const int MAX_RECORDS = 20;

struct PharmacyRecord {
    string id;
    string customerName;
    string medicine;
    int quantity;
    int priority;
    int arrivalOrder;
};

void showBanner() {
    time_t now = time(0);
    tm *local = localtime(&now);
    cout << "\n============================================================\n";
    cout << "             DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                       ASSIGNMENT 3\n";
    cout << "============================================================\n";
    cout << "Student Name : " << STUDENT_NAME << '\n';
    cout << "Roll Number  : " << ROLL_NUMBER << '\n';
    cout << "Date         : " << put_time(local, "%d-%m-%Y") << '\n';
    cout << "Time         : " << put_time(local, "%H:%M:%S") << '\n';
    cout << "System       : Pharmacy Service Counter\n";
    cout << "============================================================\n";
}

int calculatePriority(int k) {
    return ((k * (U + 2) + T) % 3) + 1;
}

string makeID(int sequence) {
    string result = "17";
    if (sequence < 10) result += "0";
    result += to_string(sequence);
    return result;
}

void printRecord(const PharmacyRecord &r) {
    cout << "ID: " << r.id
         << " | Customer: " << r.customerName
         << " | Medicine: " << r.medicine
         << " | Qty: " << r.quantity
         << " | Priority: " << r.priority << '\n';
}

void printRecordCompact(const PharmacyRecord &r) {
    cout << '[' << r.id << " | " << r.customerName
         << " | P" << r.priority << ']';
}

void generateRecords(PharmacyRecord records[]) {
    const string names[MAX_RECORDS] = {
        "Ahmer Ebad Jahangiri", "Hamza Khan", "Ayesha Noor",
        "Usman Ali", "Fatima Shah", "Bilal Ahmed",
        "Hira Iqbal", "Saad Hussain", "Maryam Tariq",
        "Danish Raza"
    };
    const string medicines[MAX_RECORDS] = {
        "Paracetamol", "Cetirizine", "Vitamin C", "Amoxicillin",
        "Cough Syrup", "Ibuprofen", "ORS Sachets",
        "Antacid", "Vitamin D", "Bandages"
    };
    const int quantities[MAX_RECORDS] = {2, 1, 3, 1, 2, 1, 4, 2, 1, 3};

    for (int i = 0; i < RECORD_COUNT; ++i) {
        records[i].id = makeID(i + 1);
        records[i].customerName = names[i];
        records[i].medicine = medicines[i];
        records[i].quantity = quantities[i];
        records[i].priority = calculatePriority(i + 1);
        records[i].arrivalOrder = i + 1;
    }
}

void displayRecords(const PharmacyRecord records[], int count) {
    cout << "\n--------------- PHARMACY RECORDS ---------------\n";
    for (int i = 0; i < count; ++i) {
        printRecord(records[i]);
    }
    cout << "Total records: " << count << "\n";
}

struct QueueNode {
    PharmacyRecord data;
    QueueNode *next;
    QueueNode(const PharmacyRecord &value) : data(value), next(NULL) {}
};

class LinkedQueue {
private:
    QueueNode *frontNode;
    QueueNode *rearNode;
    int count;

public:
    LinkedQueue() : frontNode(NULL), rearNode(NULL), count(0) {}

    ~LinkedQueue() {
        while (!isEmpty()) { PharmacyRecord ignored; dequeue(ignored); }
    }

    bool isEmpty() const {
        return frontNode == NULL;
    }

    int size() const {
        return count;
    }

    void enqueue(const PharmacyRecord &record) {
        QueueNode *node = new QueueNode(record);
        if (isEmpty()) {
            frontNode = rearNode = node;
        } else {
            rearNode->next = node;
            rearNode = node;
        }
        ++count;
        cout << "Enqueued " << record.id << " successfully.\n";
    }

    bool dequeue(PharmacyRecord &removed) {
        if (isEmpty()) {
            cout << "Queue is empty. Dequeue is not possible.\n";
            return false;
        }
        QueueNode *temp = frontNode;
        removed = temp->data;
        frontNode = frontNode->next;
        if (frontNode == NULL) rearNode = NULL;
        delete temp;
        --count;
        cout << "Dequeued record " << removed.id << ".\n";
        return true;
    }

    bool front(PharmacyRecord &value) const {
        if (isEmpty()) return false;
        value = frontNode->data;
        return true;
    }

    bool rear(PharmacyRecord &value) const {
        if (isEmpty()) return false;
        value = rearNode->data;
        return true;
    }

    void display() const {
        cout << "\nQUEUE (FIFO: first arrival is served first)\n";
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        QueueNode *current = frontNode;
        while (current != NULL) {
            printRecordCompact(current->data);
            cout << " -> ";
            current = current->next;
        }
        cout << "NULL\n";
        cout << "Queue size: " << count << '\n';
    }

    void showEnds() const {
        PharmacyRecord value;
        if (front(value)) {
            cout << "Front: ";
            printRecordCompact(value);
            cout << '\n';
        } else cout << "Front: none\n";

        if (rear(value)) {
            cout << "Rear : ";
            printRecordCompact(value);
            cout << '\n';
        } else cout << "Rear : none\n";

        cout << "Current size: " << count << '\n';
    }
};

struct PriorityNode {
    PharmacyRecord data;
    PriorityNode *next;
    PriorityNode(const PharmacyRecord &value) : data(value), next(NULL) {}
};

class SortedPriorityQueue {
private:
    PriorityNode *head;
    int count;

public:
    SortedPriorityQueue() : head(NULL), count(0) {}

    ~SortedPriorityQueue() {
        PharmacyRecord ignored;
        while (removeHighest(ignored)) {}
    }

    bool isEmpty() const { return head == NULL; }

    void insert(const PharmacyRecord &record) {
        PriorityNode *node = new PriorityNode(record);

        // Stable insertion: equal-priority older records remain before newer ones.
        if (head == NULL || record.priority < head->data.priority) {
            node->next = head;
            head = node;
        } else {
            PriorityNode *current = head;
            while (current->next != NULL &&
                   current->next->data.priority <= record.priority) {
                current = current->next;
            }
            node->next = current->next;
            current->next = node;
        }
        ++count;
        cout << "Inserted " << record.id
             << " (priority " << record.priority << ").\n";
    }

    bool removeHighest(PharmacyRecord &served) {
        if (isEmpty()) return false;
        PriorityNode *temp = head;
        served = temp->data;
        head = head->next;
        delete temp;
        --count;
        return true;
    }

    void display() const {
        cout << "Priority Queue: ";
        if (isEmpty()) {
            cout << "empty\n";
            return;
        }
        PriorityNode *current = head;
        while (current != NULL) {
            cout << '[' << current->data.id
                 << ", P" << current->data.priority << ']';
            if (current->next) cout << " -> ";
            current = current->next;
        }
        cout << "\n";
    }

    void serveAll() {
        cout << "\nPRIORITY SERVING ORDER\n";
        int number = 1;
        PharmacyRecord served;
        while (removeHighest(served)) {
            cout << number++ << ". ";
            printRecord(served);
        }
        cout << "All priority records have been served.\n";
    }
};

struct DequeNode {
    PharmacyRecord data;
    DequeNode *previous;
    DequeNode *next;
    DequeNode(const PharmacyRecord &value)
        : data(value), previous(NULL), next(NULL) {}
};

class LinkedDeque {
private:
    DequeNode *frontNode;
    DequeNode *rearNode;
    int count;

public:
    LinkedDeque() : frontNode(NULL), rearNode(NULL), count(0) {}

    ~LinkedDeque() {
        PharmacyRecord ignored;
        while (deleteFront(ignored)) {}
    }

    bool isEmpty() const { return frontNode == NULL; }

    void insertFront(const PharmacyRecord &record) {
        DequeNode *node = new DequeNode(record);
        if (isEmpty()) frontNode = rearNode = node;
        else {
            node->next = frontNode;
            frontNode->previous = node;
            frontNode = node;
        }
        ++count;
        cout << "Inserted at front: " << record.id << '\n';
    }

    void insertRear(const PharmacyRecord &record) {
        DequeNode *node = new DequeNode(record);
        if (isEmpty()) frontNode = rearNode = node;
        else {
            node->previous = rearNode;
            rearNode->next = node;
            rearNode = node;
        }
        ++count;
        cout << "Inserted at rear: " << record.id << '\n';
    }

    bool deleteFront(PharmacyRecord &removed) {
        if (isEmpty()) {
            cout << "Deque is empty; cannot delete front.\n";
            return false;
        }
        DequeNode *temp = frontNode;
        removed = temp->data;
        frontNode = frontNode->next;
        if (frontNode) frontNode->previous = NULL;
        else rearNode = NULL;
        delete temp;
        --count;
        cout << "Deleted from front: " << removed.id << '\n';
        return true;
    }

    bool deleteRear(PharmacyRecord &removed) {
        if (isEmpty()) {
            cout << "Deque is empty; cannot delete rear.\n";
            return false;
        }
        DequeNode *temp = rearNode;
        removed = temp->data;
        rearNode = rearNode->previous;
        if (rearNode) rearNode->next = NULL;
        else frontNode = NULL;
        delete temp;
        --count;
        cout << "Deleted from rear: " << removed.id << '\n';
        return true;
    }

    void display() const {
        cout << "Deque (front <-> rear): ";
        if (isEmpty()) {
            cout << "empty\n";
            return;
        }
        DequeNode *current = frontNode;
        while (current) {
            cout << '[' << current->data.id << ']';
            if (current->next) cout << " <-> ";
            current = current->next;
        }
        cout << "\nSize: " << count << '\n';
    }
};

void copyRecords(const PharmacyRecord source[], PharmacyRecord target[], int count) {
    for (int i = 0; i < count; ++i) target[i] = source[i];
}

int linearSearch(const PharmacyRecord records[], int count,
                 const string &target, int &comparisons) {
    comparisons = 0;
    for (int i = 0; i < count; ++i) {
        ++comparisons;
        cout << "Comparison " << comparisons << ": "
             << records[i].id << " with " << target << '\n';
        if (records[i].id == target) return i;
    }
    return -1;
}

void bubbleSortByID(PharmacyRecord records[], int count) {
    for (int i = 0; i < count - 1; ++i) {
        for (int j = 0; j < count - i - 1; ++j) {
            if (records[j].id > records[j + 1].id) {
                PharmacyRecord temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
}

int binarySearch(const PharmacyRecord records[], int count,
                 const string &target, int &comparisons) {
    int low = 0;
    int high = count - 1;
    comparisons = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        ++comparisons;
        cout << "low=" << low << ", mid=" << mid
             << ", high=" << high
             << " | checking " << records[mid].id << '\n';

        if (records[mid].id == target) return mid;
        if (records[mid].id < target) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

void runQueuePractical(const PharmacyRecord records[]) {
    cout << "\n========== PART 1: LINKED-LIST QUEUE ==========\n";
    LinkedQueue queue;
    for (int i = 0; i < RECORD_COUNT; ++i) queue.enqueue(records[i]);
    queue.display();

    cout << "\nRemoving the first three records:\n";
    for (int i = 0; i < 3; ++i) {
        PharmacyRecord removed;
        queue.dequeue(removed);
        queue.showEnds();
        queue.display();
    }

    cout << "\nDemonstrating empty queue handling:\n";
    LinkedQueue emptyQueue;
    PharmacyRecord ignored;
    emptyQueue.dequeue(ignored);
    emptyQueue.display();
}

void runPriorityPractical(const PharmacyRecord records[]) {
    cout << "\n========== PART 2: PRIORITY QUEUE ==========\n";
    SortedPriorityQueue priorityQueue;
    for (int i = 0; i < RECORD_COUNT; ++i) {
        priorityQueue.insert(records[i]);
        priorityQueue.display();
    }

    PharmacyRecord vip;
    vip.id = "1799";
    vip.customerName = "VIP Customer";
    vip.medicine = "Emergency Medicine";
    vip.quantity = 1;
    vip.priority = 1;
    vip.arrivalOrder = 99;
    cout << "\nAdding VIP record with priority 1:\n";
    priorityQueue.insert(vip);
    priorityQueue.display();
    priorityQueue.serveAll();
}

void runDequePractical(const PharmacyRecord records[]) {
    cout << "\n========== PART 3: DOUBLY-LINKED DEQUE ==========\n";
    LinkedDeque deque;
    for (int i = 0; i < RECORD_COUNT; ++i) {
        deque.insertRear(records[i]);
        deque.display();
    }

    PharmacyRecord vip;
    vip.id = "1799";
    vip.customerName = "VIP Customer";
    vip.medicine = "Emergency Medicine";
    vip.quantity = 1;
    vip.priority = 1;
    vip.arrivalOrder = 99;

    deque.insertFront(vip);
    deque.display();

    PharmacyRecord removed;
    deque.deleteRear(removed); // most recently arrived original record
    deque.display();

    deque.deleteFront(removed);
    deque.display();

    deque.insertRear(records[RECORD_COUNT - 1]);
    deque.display();
}

void runSearchPractical(const PharmacyRecord records[]) {
    cout << "\n========== PART 4: ARRAY SEARCHING ==========\n";
    const string existingID = "1708";
    const string missingID = "1700";
    int comparisons = 0;

    cout << "\nLINEAR SEARCH - existing ID " << existingID << '\n';
    int result = linearSearch(records, RECORD_COUNT, existingID, comparisons);
    cout << (result >= 0 ? "Found at index " : "Not found. ");
    if (result >= 0) cout << result << '\n';
    cout << "Comparisons: " << comparisons << '\n';

    cout << "\nLINEAR SEARCH - missing ID " << missingID << '\n';
    result = linearSearch(records, RECORD_COUNT, missingID, comparisons);
    cout << (result >= 0 ? "Found.\n" : "Not found.\n");
    cout << "Comparisons: " << comparisons << '\n';

    PharmacyRecord sorted[MAX_RECORDS];
    copyRecords(records, sorted, RECORD_COUNT);
    bubbleSortByID(sorted, RECORD_COUNT);

    cout << "\nSorted array for binary search:\n";
    for (int i = 0; i < RECORD_COUNT; ++i) {
        cout << sorted[i].id << (i + 1 == RECORD_COUNT ? "\n" : " ");
    }

    cout << "\nBINARY SEARCH - existing ID " << existingID << '\n';
    result = binarySearch(sorted, RECORD_COUNT, existingID, comparisons);
    cout << (result >= 0 ? "Found at sorted index " : "Not found. ");
    if (result >= 0) cout << result << '\n';
    cout << "Comparisons: " << comparisons << '\n';

    cout << "\nBINARY SEARCH - missing ID " << missingID << '\n';
    result = binarySearch(sorted, RECORD_COUNT, missingID, comparisons);
    cout << (result >= 0 ? "Found.\n" : "Not found.\n");
    cout << "Comparisons: " << comparisons << '\n';
}

void showPersonalizedCalculations() {
    cout << "\nPERSONALIZED PARAMETERS\n";
    cout << "RR = 17, T = 1, U = 7\n";
    cout << "N = 8 + (17 mod 5) = " << RECORD_COUNT << '\n';
    cout << "VIP ID = 1799, priority = 1\n";
    cout << "Existing Search ID = 1708\n";
    cout << "Missing Search ID = 1700\n";
    cout << "Priority(k) = ((k * (7 + 2) + 1) mod 3) + 1\n";
    cout << "For k=1..10, generated priority is 2 for each original record.\n";
}

void showMenu() {
    cout << "\n================ MAIN MENU ================\n";
    cout << "1. Show personalized parameters\n";
    cout << "2. Display generated pharmacy records\n";
    cout << "3. Run linked-list queue practical\n";
    cout << "4. Run sorted priority queue practical\n";
    cout << "5. Run doubly-linked deque practical\n";
    cout << "6. Run linear and binary search practical\n";
    cout << "7. Run all assignment demonstrations\n";
    cout << "0. Exit\n";
    cout << "Select an option: ";
}

int main() {
    showBanner();

    PharmacyRecord records[MAX_RECORDS];
    generateRecords(records);

    int choice;
    do {
        showMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter a number from the menu.\n";
            continue;
        }

        switch (choice) {
            case 1:
                showPersonalizedCalculations();
                break;
            case 2:
                displayRecords(records, RECORD_COUNT);
                break;
            case 3:
                runQueuePractical(records);
                break;
            case 4:
                runPriorityPractical(records);
                break;
            case 5:
                runDequePractical(records);
                break;
            case 6:
                runSearchPractical(records);
                break;
            case 7:
                showPersonalizedCalculations();
                displayRecords(records, RECORD_COUNT);
                runQueuePractical(records);
                runPriorityPractical(records);
                runDequePractical(records);
                runSearchPractical(records);
                break;
            case 0:
                cout << "Thank you. Assignment 3 program closed.\n";
                break;
            default:
                cout << "Invalid option. Please try again.\n";
        }
    } while (choice != 0);

    return 0;
}
