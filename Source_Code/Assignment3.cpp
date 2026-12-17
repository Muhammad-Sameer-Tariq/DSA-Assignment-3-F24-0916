/*
=====================================================================
 DATA STRUCTURES AND ALGORITHMS
 ASSIGNMENT 3 - Implementation of Data Structures in Real-World Systems
 Assigned System : Ride-Hailing Dispatch System (Units digit U = 6)

 Student Name : Muhammad Sameer Tariq
 Roll Number  : F24-0916
 Section      : BSCS 5th C

 Personalized parameters (last two digits of roll number = 16):
   RR = 16, T = 1, U = 6
   N  = 8 + (RR mod 5) = 8 + 1 = 9
   Record IDs        = 1601 ... 1609
   Priority(k)       = ((k * (U + 2) + T) mod 3) + 1
   VIP Record ID     = 1699 (priority 1)
   Existing SearchID = 16 + ((16 mod 9) + 1) = 1608
   Missing ID        = 1600

 NOTE: All data structures (queue, priority queue, deque, searching and
 sorting) are implemented from scratch. No STL containers/algorithms are used.
=====================================================================
*/

#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>

using namespace std;

// ------------------------- Personalized constants -------------------------
const int RR       = 16;
const int TENS     = 1;
const int UNITS    = 6;
const int N        = 8 + (RR % 5);          // 9 records
const string NS = "1608";  // Existing SearchID = RR followed by ((RR mod N)+1)
const string MS = "1600";  // MissingID = RR followed by 00
const string VID = "1699";                  // VIP record ID = RR followed by 99

// ------------------------------ Record struct -----------------------------
struct RideRecord {
    string id;          // Record ID (e.g. 1601)
    string passenger;   // Passenger / customer name
    string pickup;      // Pickup location
    string dropoff;     // Drop-off location
    string rideType;    // Ride category (Bike, Car, Rickshaw, VIP ...)
    int priority;       // 1 = Highest, 2 = Medium, 3 = Normal
};

// ------------------------------ Helper funcs ------------------------------
string twoDigit(int value) {
    if (value < 10) return "0" + to_string(value);
    return to_string(value);
}

void printBanner() {
    time_t now = time(0);
    struct tm *localTime = localtime(&now);
    char dateText[64];
    char timeText[64];
    strftime(dateText, sizeof(dateText), "%d %B %Y", localTime);
    strftime(timeText, sizeof(timeText), "%I:%M:%S %p", localTime);

    cout << "========================================================\n";
    cout << "              DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                     ASSIGNMENT 3\n";
    cout << "\n";
    cout << "Student Name : Muhammad Sameer Tariq\n";
    cout << "Roll Number  : F24-0916\n";
    cout << "Date         : " << dateText << "\n";
    cout << "Time         : " << timeText << "\n";
    cout << "========================================================\n";
}

void printRecordLine(const RideRecord &r) {
    cout << left
         << setw(6)  << r.id
         << setw(28) << r.passenger
         << setw(42) << (r.pickup + " -> " + r.dropoff)
         << setw(13) << r.rideType
         << "P" << r.priority << "\n";
}

void printTableHeader() {
    cout << left
         << setw(6)  << "ID"
         << setw(28) << "Passenger"
         << setw(42) << "Route (Pickup -> Drop-off)"
         << setw(13) << "Ride Type"
         << "Priority\n";
    cout << string(93, '-') << "\n";
}

void printRecordDetailed(const RideRecord &r) {
    cout << "ID       : " << r.id << "\n";
    cout << "Name     : " << r.passenger << "\n";
    cout << "Route    : " << r.pickup << " -> " << r.dropoff << "\n";
    cout << "Ride Type: " << r.rideType << "\n";
    cout << "Priority : " << r.priority << " ("
         << (r.priority == 1 ? "Highest" : (r.priority == 2 ? "Medium" : "Normal"))
         << ")\n";
}

// --------------------- Generate personalized data ------------------------
// Priority(k) = ((k * (U + 2) + T) mod 3) + 1
int calcPriority(int k) {
    return ((k * (UNITS + 2) + TENS) % 3) + 1;
}

void generateRecords(RideRecord records[]) {
    // Record 1 must contain the student's own full name.
    records[0].passenger = "Muhammad Sameer Tariq";
    records[0].pickup    = "Bus Stand";
    records[0].dropoff   = "Gomal University";
    records[0].rideType  = "Car";

    records[1].passenger = "Ayesha Khan";
    records[1].pickup    = "Kachehry Bazaar";
    records[1].dropoff   = "DHQ Teaching Hospital";
    records[1].rideType  = "Rickshaw";

    records[2].passenger = "Bilal Ahmad";
    records[2].pickup    = "Circuit House";
    records[2].dropoff   = "Railway Station";
    records[2].rideType  = "Car";

    records[3].passenger = "Hira Bibi";
    records[3].pickup    = "Gomal University";
    records[3].dropoff   = "Kachehry Bazaar";
    records[3].rideType  = "Bike";

    records[4].passenger = "Usman Shah";
    records[4].pickup    = "DHQ Teaching Hospital";
    records[4].dropoff   = "Cricket Stadium";
    records[4].rideType  = "Rickshaw";

    records[5].passenger = "Zainab Gul";
    records[5].pickup    = "Railway Station";
    records[5].dropoff   = "Circuit House";
    records[5].rideType  = "Car";

    records[6].passenger = "Hamza Ali";
    records[6].pickup    = "Cricket Stadium";
    records[6].dropoff   = "Bus Stand";
    records[6].rideType  = "Bike";

    records[7].passenger = "Sana Iqbal";
    records[7].pickup    = "Kachehry Bazaar";
    records[7].dropoff   = "Gomal University";
    records[7].rideType  = "Car";

    records[8].passenger = "Fahad Raza";
    records[8].pickup    = "Bus Stand";
    records[8].dropoff   = "DHQ Teaching Hospital";
    records[8].rideType  = "Rickshaw";

    for (int k = 1; k <= N; k++) {
        records[k - 1].id       = to_string(RR) + twoDigit(k);
        records[k - 1].priority = calcPriority(k);
    }
}

RideRecord makeVipRecord() {
    RideRecord vip;
    vip.id        = VID;
    vip.passenger = "VIP Passenger (Protocol)";
    vip.pickup    = "Circuit House";
    vip.dropoff   = "Gomal University";
    vip.rideType  = "VIP Protocol";
    vip.priority  = 1;                  // VIP record must have priority 1
    return vip;
}

void displayGeneratedRecords(const RideRecord records[]) {
    cout << "\n---------------- GENERATED RIDE RECORDS ----------------\n";
    cout << "RR = " << RR << ", T = " << TENS << ", U = " << UNITS
         << ", N = " << N << "\n\n";
    printTableHeader();
    for (int i = 0; i < N; i++) {
        printRecordLine(records[i]);
    }
    cout << string(93, '-') << "\n";
    cout << "VIP Record ID     : " << VID << " (Priority 1)\n";
    cout << "Existing SearchID : " << NS << "\n";
    cout << "Missing ID        : " << MS << "\n";
}

void displayParameters() {
    cout << "\n================ PERSONALIZED PARAMETERS ================\n";
    cout << "University Roll Number        : F24-0916\n";
    cout << "Last two digits (RR)          : " << RR << "\n";
    cout << "Tens digit (T)                : " << TENS << "\n";
    cout << "Units digit (U)               : " << UNITS << "\n";
    cout << "Assigned system (U = 6)       : Ride-Hailing Dispatch System\n";
    cout << "Number of records N           : 8 + (16 mod 5) = " << N << "\n";
    cout << "Record IDs                    : 1601 ... " << (RR * 100 + N) << "\n";
    cout << "Priority formula              : ((k * (6 + 2) + 1) mod 3) + 1\n";
    cout << "VIP Record ID                 : " << VID << "\n";
    cout << "Existing SearchID             : 16" << twoDigit((RR % N) + 1)
         << "  (16 + ((16 mod 9) + 1) = 1608)\n";
    cout << "Missing ID                    : " << MS << "\n";
    cout << "Priority values               : ";
    for (int k = 1; k <= N; k++) {
        cout << "k=" << k << " -> " << calcPriority(k);
        if (k < N) cout << ", ";
    }
    cout << "\n";
    cout << "==========================================================\n";
}

// =========================================================================
// PART 1 : QUEUE USING A SINGLY LINKED LIST (FIFO)
// =========================================================================
struct QueueNode {
    RideRecord data;
    QueueNode *next;
};

class LinkedQueue {
private:
    QueueNode *frontPtr;
    QueueNode *rearPtr;
    int count;

public:
    LinkedQueue() : frontPtr(0), rearPtr(0), count(0) {}

    ~LinkedQueue() {
        RideRecord temp;
        while (!isEmpty()) {
            dequeue(temp);
        }
    }

    bool isEmpty() const {
        return frontPtr == 0;
    }

    int size() const {
        return count;
    }

    // Insert at the rear of the queue
    void enqueue(const RideRecord &r) {
        QueueNode *newNode = new QueueNode;
        newNode->data = r;
        newNode->next = 0;

        if (rearPtr == 0) {            // queue was empty
            frontPtr = newNode;
            rearPtr  = newNode;
        } else {
            rearPtr->next = newNode;   // link old rear to new node
            rearPtr = newNode;         // new node becomes the rear
        }
        count++;
    }

    // Remove from the front of the queue (FIFO)
    bool dequeue(RideRecord &removed) {
        if (isEmpty()) {
            return false;
        }
        QueueNode *temp = frontPtr;
        removed = temp->data;
        frontPtr = frontPtr->next;
        if (frontPtr == 0) {           // queue became empty
            rearPtr = 0;
        }
        delete temp;
        count--;
        return true;
    }

    bool front(RideRecord &out) const {
        if (isEmpty()) return false;
        out = frontPtr->data;
        return true;
    }

    bool rear(RideRecord &out) const {
        if (isEmpty()) return false;
        out = rearPtr->data;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Queue is EMPTY.\n";
            return;
        }
        printTableHeader();
        QueueNode *cur = frontPtr;
        while (cur != 0) {
            printRecordLine(cur->data);
            cur = cur->next;
        }
        cout << string(93, '-') << "\n";
        cout << "Front -> Rear | Size = " << count << "\n";
    }
};

void runPart1(const RideRecord records[]) {
    cout << "\n=========================================================\n";
    cout << " PART 1 : QUEUE USING A SINGLY LINKED LIST (FIFO)\n";
    cout << "=========================================================\n";

    LinkedQueue q;

    // Step 1 : Insert all N generated records in original order
    cout << "\n[1] Enqueue all " << N << " generated records in original order:\n";
    for (int i = 0; i < N; i++) {
        q.enqueue(records[i]);
        cout << "  Enqueued " << records[i].id << " (" << records[i].passenger
             << ", Priority " << records[i].priority << ")\n";
    }

    // Step 2 : Display the complete queue
    cout << "\n[2] Complete Queue after inserting all records:\n";
    q.display();

    // Step 3 & 4 : Dequeue the first three records one at a time
    for (int i = 1; i <= 3; i++) {
        RideRecord out;
        bool ok = q.dequeue(out);
        cout << "\n[3." << i << "] Dequeue #" << i << " : ";
        if (ok) {
            cout << "Removed " << out.id << " (" << out.passenger << ")\n";
        } else {
            cout << "Queue was empty - nothing removed.\n";
        }

        RideRecord f, r;
        cout << "  After Dequeue #" << i << ":\n";
        if (q.front(f)) {
            cout << "    Front    : " << f.id << " (" << f.passenger << ")\n";
        } else {
            cout << "    Front    : Queue is empty\n";
        }
        if (q.rear(r)) {
            cout << "    Rear     : " << r.id << " (" << r.passenger << ")\n";
        } else {
            cout << "    Rear     : Queue is empty\n";
        }
        cout << "    Size     : " << q.size() << "\n";
        cout << "  Current Queue:\n";
        q.display();
    }

    // Step 5 : Empty queue demonstration
    cout << "\n[4] Emptying the remaining queue:\n";
    while (!q.isEmpty()) {
        RideRecord out;
        q.dequeue(out);
        cout << "  Dequeued " << out.id << " (" << out.passenger
             << ") | Remaining size = " << q.size() << "\n";
    }
    cout << "  Queue is now EMPTY (isEmpty() = " << (q.isEmpty() ? "true" : "false")
         << ")\n";

    cout << "\n[5] Attempting dequeue on the EMPTY queue:\n";
    RideRecord out;
    if (q.dequeue(out)) {
        cout << "  Dequeued " << out.id << "\n";
    } else {
        cout << "  Dequeue FAILED: Queue Underflow - the queue is empty.\n";
    }
    RideRecord f;
    cout << "  front() on empty queue: "
         << (q.front(f) ? "returns " + f.id : string("Queue is empty")) << "\n";
    cout << "  Displaying empty queue:\n";
    q.display();
}

// =========================================================================
// PART 2 : PRIORITY QUEUE USING A SORTED SINGLY LINKED LIST
// =========================================================================
struct PQNode {
    RideRecord data;
    PQNode *next;
};

class SortedPriorityQueue {
private:
    PQNode *head;

public:
    SortedPriorityQueue() : head(0) {}

    ~SortedPriorityQueue() {
        RideRecord temp;
        while (serve(temp)) { }
    }

    bool isEmpty() const {
        return head == 0;
    }

    // Insert in ascending order of priority number.
    // Records with EQUAL priority are placed AFTER already existing records
    // of the same priority, which preserves arrival order (stable / FIFO).
    void insert(const RideRecord &r) {
        PQNode *newNode = new PQNode;
        newNode->data = r;
        newNode->next = 0;

        // Case 1: insert at head if list is empty or new record has higher
        // priority (smaller number) than the head.
        if (head == 0 || r.priority < head->data.priority) {
            newNode->next = head;
            head = newNode;
            return;
        }

        // Case 2: walk while the current node has priority <= new priority.
        // Equal priority nodes are skipped, so the new record is inserted
        // after them -> earlier arrival is served first.
        PQNode *cur = head;
        while (cur->next != 0 && cur->next->data.priority <= r.priority) {
            cur = cur->next;
        }
        newNode->next = cur->next;
        cur->next = newNode;
    }

    // Remove and return the head (highest priority / earliest arrival)
    bool serve(RideRecord &out) {
        if (head == 0) return false;
        PQNode *temp = head;
        out = temp->data;
        head = head->next;
        delete temp;
        return true;
    }

    void display() const {
        if (head == 0) {
            cout << "Priority Queue is EMPTY.\n";
            return;
        }
        printTableHeader();
        PQNode *cur = head;
        while (cur != 0) {
            printRecordLine(cur->data);
            cur = cur->next;
        }
        cout << string(93, '-') << "\n";
        cout << "HEAD -> ... -> TAIL (served from HEAD)\n";
    }
};

void runPart2(const RideRecord records[]) {
    cout << "\n=========================================================\n";
    cout << " PART 2 : PRIORITY QUEUE USING A SORTED SINGLY LINKED LIST\n";
    cout << "=========================================================\n";
    cout << "Rule: ascending priority number (1 before 2 before 3).\n";
    cout << "Equal priority: the record that arrived earlier is placed first.\n";

    SortedPriorityQueue pq;

    // Insert all N records individually and display after every insertion
    for (int i = 0; i < N; i++) {
        cout << "\n---------------------------------------------------------\n";
        cout << "Inserting record " << records[i].id << " (Priority "
             << records[i].priority << ")\n";
        cout << "---------------------------------------------------------\n";
        pq.insert(records[i]);
        cout << "Priority Queue after inserting " << records[i].id << ":\n";
        pq.display();
    }

    // Remove and serve all records one at a time
    cout << "\n================ SERVING ORDER (REMOVING ALL RECORDS) ================\n";
    int served = 0;
    string order = "";
    RideRecord out;
    while (pq.serve(out)) {
        served++;
        cout << "Serve #" << served << " -> ID " << out.id
             << " | " << out.passenger
             << " | Priority " << out.priority << "\n";
        if (served > 1) order += ", ";
        order += out.id + " (P" + to_string(out.priority) + ")";
    }
    cout << "\nServing Order: " << order << "\n";
    cout << "Total records served: " << served << "\n";
    cout << "Priority Queue is now " << (pq.isEmpty() ? "EMPTY" : "NOT EMPTY") << ".\n";
}

// =========================================================================
// PART 3 : DEQUE USING A DOUBLY LINKED LIST
// =========================================================================
struct DNode {
    RideRecord data;
    DNode *prev;
    DNode *next;
};

class Deque {
private:
    DNode *head;   // front
    DNode *tail;   // rear
    int count;

public:
    Deque() : head(0), tail(0), count(0) {}

    ~Deque() {
        RideRecord temp;
        while (deleteFront(temp)) { }
    }

    bool isEmpty() const { return head == 0; }
    int size() const { return count; }

    // Insert at the front (head)
    void insertFront(const RideRecord &r) {
        DNode *newNode = new DNode;
        newNode->data = r;
        newNode->prev = 0;
        newNode->next = head;

        if (head == 0) {              // deque was empty
            head = tail = newNode;
        } else {
            head->prev = newNode;
            head = newNode;
        }
        count++;
    }

    // Insert at the rear (tail)
    void insertRear(const RideRecord &r) {
        DNode *newNode = new DNode;
        newNode->data = r;
        newNode->prev = tail;
        newNode->next = 0;

        if (tail == 0) {              // deque was empty
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }

    bool deleteFront(RideRecord &out) {
        if (head == 0) return false;
        DNode *temp = head;
        out = temp->data;
        head = head->next;
        if (head != 0) {
            head->prev = 0;
        } else {
            tail = 0;                  // deque became empty
        }
        delete temp;
        count--;
        return true;
    }

    bool deleteRear(RideRecord &out) {
        if (tail == 0) return false;
        DNode *temp = tail;
        out = temp->data;
        tail = tail->prev;
        if (tail != 0) {
            tail->next = 0;
        } else {
            head = 0;                  // deque became empty
        }
        delete temp;
        count--;
        return true;
    }

    void display() const {
        if (head == 0) {
            cout << "Deque is EMPTY.\n";
            return;
        }
        printTableHeader();
        DNode *cur = head;
        while (cur != 0) {
            printRecordLine(cur->data);
            cur = cur->next;
        }
        cout << string(93, '-') << "\n";
        cout << "FRONT -> ... -> REAR | Size = " << count << "\n";
        cout << "Front = " << head->data.id << " (" << head->data.passenger
             << ") | Rear = " << tail->data.id << " (" << tail->data.passenger
             << ")\n";
    }
};

void runPart3(const RideRecord records[]) {
    cout << "\n=========================================================\n";
    cout << " PART 3 : DEQUE USING A DOUBLY LINKED LIST\n";
    cout << "=========================================================\n";

    Deque dq;

    // Step 1 : Insert all N original records at the rear in arrival order
    cout << "\n[1] insertRear() for all " << N << " original records:\n";
    for (int i = 0; i < N; i++) {
        dq.insertRear(records[i]);
        cout << "  insertRear(" << records[i].id << ") -> Size = " << dq.size()
             << " | Front = " << (dq.isEmpty() ? "-" : records[0].id) << "\n";
    }
    cout << "\nDeque after inserting all original records at rear:\n";
    dq.display();

    // Step 2 : Insert the VIP record at the front
    RideRecord vip = makeVipRecord();
    cout << "\n[2] insertFront(VIP " << vip.id << ", Priority 1):\n";
    dq.insertFront(vip);
    cout << "Deque after insertFront(" << vip.id << "):\n";
    dq.display();

    // Step 3 : Remove the most recently arrived original record from rear
    RideRecord out;
    cout << "\n[3] deleteRear() - removes the most recently arrived original record:\n";
    if (dq.deleteRear(out)) {
        cout << "  Removed from rear: " << out.id << " (" << out.passenger << ")\n";
    }
    cout << "Deque after deleteRear():\n";
    dq.display();

    // Step 4 : Demonstrate deletion from the front end
    cout << "\n[4] deleteFront() - removes the record at the front end:\n";
    if (dq.deleteFront(out)) {
        cout << "  Removed from front: " << out.id << " (" << out.passenger << ")\n";
    }
    cout << "Deque after deleteFront():\n";
    dq.display();

    // Step 5 : Demonstrate insertion at the front and rear again
    RideRecord urgent;
    urgent.id        = "1610";
    urgent.passenger = "Urgent Priority Booking";
    urgent.pickup    = "DHQ Teaching Hospital";
    urgent.dropoff   = "Circuit House";
    urgent.rideType  = "Car";
    urgent.priority  = 1;

    cout << "\n[5] insertFront(urgent record 1610):\n";
    dq.insertFront(urgent);
    cout << "Deque after insertFront(1610):\n";
    dq.display();

    cout << "\n[6] deleteRear() again:\n";
    if (dq.deleteRear(out)) {
        cout << "  Removed from rear: " << out.id << " (" << out.passenger << ")\n";
    }
    cout << "Deque after deleteRear():\n";
    dq.display();

    cout << "\n[7] deleteFront() and deleteRear() until the deque becomes empty:\n";
    bool takeFront = true;
    while (!dq.isEmpty()) {
        RideRecord tmp;
        if (takeFront) {
            if (dq.deleteFront(tmp))
                cout << "  deleteFront() removed " << tmp.id << "\n";
        } else {
            if (dq.deleteRear(tmp))
                cout << "  deleteRear()  removed " << tmp.id << "\n";
        }
        takeFront = !takeFront;
    }
    cout << "Deque is now EMPTY.\n";
    dq.display();
}

// =========================================================================
// PART 4 : SEARCHING IN UNSORTED AND SORTED ARRAYS
// =========================================================================

// A. Linear search on unsorted array
int linearSearch(const RideRecord arr[], int n, const string &key, int &comparisons) {
    comparisons = 0;
    for (int i = 0; i < n; i++) {
        comparisons++;
        if (arr[i].id == key) {
            return i;
        }
    }
    return -1;
}

// Bubble sort the array of records in ascending order of record ID
void sortById(RideRecord arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            if (arr[j].id > arr[j + 1].id) {
                RideRecord temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// B. Binary search on sorted array, printing low, mid, high each iteration
int binarySearch(const RideRecord arr[], int n, const string &key, int &comparisons) {
    int low = 0;
    int high = n - 1;
    int iteration = 0;
    comparisons = 0;

    while (low <= high) {
        iteration++;
        int mid = low + (high - low) / 2;
        comparisons++;
        cout << "  Iteration " << iteration << ": low = " << low
             << ", mid = " << mid << ", high = " << high
             << " -> comparing key \"" << key << "\" with ID \""
             << arr[mid].id << "\"\n";

        if (arr[mid].id == key) {
            cout << "    Key matched at index " << mid
                 << " (comparison " << comparisons << ")\n";
            return mid;
        } else if (arr[mid].id < key) {
            cout << "    " << arr[mid].id << " < " << key
                 << " -> search in RIGHT half (low = mid + 1)\n";
            low = mid + 1;
        } else {
            cout << "    " << arr[mid].id << " > " << key
                 << " -> search in LEFT half (high = mid - 1)\n";
            high = mid - 1;
        }
    }
    cout << "  Loop ended because low (" << low << ") > high (" << high
         << ") - key not present.\n";
    return -1;
}

void displayArray(const RideRecord arr[], int n, const string &title) {
    cout << title << "\n";
    cout << left
         << setw(5)  << "Idx"
         << setw(6)  << "ID"
         << setw(28) << "Passenger"
         << setw(42) << "Route (Pickup -> Drop-off)"
         << setw(13) << "Ride Type"
         << "Priority\n";
    cout << string(93, '-') << "\n";
    for (int i = 0; i < n; i++) {
        cout << left << setw(5) << i;
        printRecordLine(arr[i]);
    }
    cout << string(93, '-') << "\n";
}

void runPart4(const RideRecord records[]) {
    cout << "\n=========================================================\n";
    cout << " PART 4 : SEARCHING IN UNSORTED AND SORTED ARRAYS\n";
    cout << "=========================================================\n";

    RideRecord arr[N];
    for (int i = 0; i < N; i++) {
        arr[i] = records[i];
    }

    cout << "\nPersonalized Search Targets:\n";
    cout << "  Existing SearchID = " << NS << "  (16 + ((16 mod 9) + 1))\n";
    cout << "  MissingID         = " << MS << "  (16 + 00)\n";

    // ---------------- A. LINEAR SEARCH (unsorted array) ----------------
    cout << "\n----------------- A. LINEAR SEARCH (UNSORTED) -----------------\n";
    displayArray(arr, N, "Original unsorted array of records:");

    int comparisons = 0;
    int linearExistingComps = 0, linearMissingComps = 0;
    int binaryExistingComps = 0, binaryMissingComps = 0;

    int idx = linearSearch(arr, N, NS, comparisons);
    linearExistingComps = comparisons;
    cout << "Linear Search for EXISTING SearchID \"" << NS << "\":\n";
    if (idx != -1) {
        cout << "  FOUND at index " << idx << " after " << comparisons
             << " comparisons.\n";
        cout << "  Record details:\n";
        printRecordDetailed(arr[idx]);
    } else {
        cout << "  NOT FOUND after " << comparisons << " comparisons.\n";
    }

    idx = linearSearch(arr, N, MS, comparisons);
    linearMissingComps = comparisons;
    cout << "Linear Search for MISSING ID \"" << MS << "\":\n";
    if (idx != -1) {
        cout << "  FOUND at index " << idx << " after " << comparisons
             << " comparisons.\n";
    } else {
        cout << "  NOT FOUND after " << comparisons
             << " comparisons (entire array scanned).\n";
    }

    // ---------------- B. BINARY SEARCH (sorted array) ----------------
    cout << "\n----------------- B. BINARY SEARCH (SORTED) -----------------\n";
    cout << "Sorting the same array in ascending order of Record ID (bubble sort):\n";
    sortById(arr, N);
    displayArray(arr, N, "Sorted array by Record ID (ascending):");

    cout << "Binary Search for EXISTING SearchID \"" << NS << "\":\n";
    idx = binarySearch(arr, N, NS, comparisons);
    binaryExistingComps = comparisons;
    if (idx != -1) {
        cout << "  FOUND at index " << idx << " after " << comparisons
             << " comparisons.\n";
        cout << "  Record details:\n";
        printRecordDetailed(arr[idx]);
    } else {
        cout << "  NOT FOUND after " << comparisons << " comparisons.\n";
    }

    cout << "Binary Search for MISSING ID \"" << MS << "\":\n";
    idx = binarySearch(arr, N, MS, comparisons);
    binaryMissingComps = comparisons;
    if (idx != -1) {
        cout << "  FOUND at index " << idx << " after " << comparisons
             << " comparisons.\n";
    } else {
        cout << "  NOT FOUND after " << comparisons << " comparisons.\n";
    }

    // Summary comparison
    cout << "\n----------------- COMPARISON SUMMARY -----------------\n";
    cout << "Linear Search (existing " << NS << ") : " << linearExistingComps
         << " comparisons (FOUND)\n";
    cout << "Linear Search (missing  " << MS << ") : " << linearMissingComps
         << " comparisons (NOT FOUND)\n";
    cout << "Binary Search (existing " << NS << ") : " << binaryExistingComps
         << " comparisons (FOUND)\n";
    cout << "Binary Search (missing  " << MS << ") : " << binaryMissingComps
         << " comparisons (NOT FOUND)\n";
}

// =========================================================================
// PART 5 : REFLECTION
// =========================================================================
void runPart5() {
    cout << "\n=========================================================\n";
    cout << " PART 5 : REFLECTION\n";
    cout << "=========================================================\n";
    cout << "\nQueues, priority queues, deques and linked lists are used in many\n";
    cout << "real systems. Queues (FIFO) handle ride requests, printer jobs, ticket\n";
    cout << "lines and call centers. Priority queues serve VIP/emergency requests\n";
    cout << "first in hospitals and dispatch systems. Deques support undo/redo\n";
    cout << "history and sliding-window problems where both ends are accessed.\n";
    cout << "Linked lists give O(1) insertion/deletion at known positions without\n";
    cout << "shifting elements, which is useful for dynamic data.\n\n";
    cout << "A sorted linked list may take more time for insertion than a binary\n";
    cout << "heap because every insertion must first scan the list to find the\n";
    cout << "correct position: O(n) in the worst case, while a binary heap inserts\n";
    cout << "in O(log n) by appending and bubbling up. Also linked-list nodes are\n";
    cout << "scattered in memory (cache-unfriendly), whereas a heap is a compact\n";
    cout << "array with good locality.\n";
    cout << "Time complexity - insertion in a sorted linked list: O(n) worst case;\n";
    cout << "insertion in a binary heap: O(log n).\n";
}

// =========================================================================
// COMPLETE DEMONSTRATION
// =========================================================================
void runAll(const RideRecord records[]) {
    runPart1(records);
    runPart2(records);
    runPart3(records);
    runPart4(records);
    runPart5();
}

// =========================================================================
// MAIN MENU
// =========================================================================
void showMenu() {
    cout << "\n===================== MAIN MENU =====================\n";
    cout << " 1. Part 1 - Queue using Singly Linked List (FIFO)\n";
    cout << " 2. Part 2 - Priority Queue using Sorted Linked List\n";
    cout << " 3. Part 3 - Deque using Doubly Linked List\n";
    cout << " 4. Part 4 - Searching (Linear Search & Binary Search)\n";
    cout << " 5. Part 5 - Reflection\n";
    cout << " 6. Run Complete Demonstration (All Parts)\n";
    cout << " 7. Show Personalized Parameters & Generated Records\n";
    cout << " 0. Exit\n";
    cout << "=====================================================\n";
    cout << "Enter your choice: ";
}

int main() {
    RideRecord records[N];
    generateRecords(records);

    printBanner();
    cout << "\nRide-Hailing Dispatch System | RR = " << RR
         << ", T = " << TENS << ", U = " << UNITS << ", N = " << N << "\n";

    int choice = -1;
    while (choice != 0) {
        showMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        switch (choice) {
            case 1: runPart1(records); break;
            case 2: runPart2(records); break;
            case 3: runPart3(records); break;
            case 4: runPart4(records); break;
            case 5: runPart5(); break;
            case 6: runAll(records); break;
            case 7:
                displayParameters();
                displayGeneratedRecords(records);
                break;
            case 0: cout << "\nThank you for using the Ride-Hailing Dispatch System.\n"; break;
            default: cout << "Invalid choice. Please select 0 - 7.\n";
        }
    }
    return 0;
}
