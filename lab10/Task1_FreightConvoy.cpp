// Lab 10 - Task 1: Smart Logistics Freight Convoy Partitioning (Linked List + Queue)
// Asad Naeem - 541495 - BSDS 3A
//
// Containers sit on a conveyor modelled as a singly linked list and are
// taken off it one node at a time, in order. Trucks arrive in a queue, each
// with capacity W, and are dequeued into the loading bays in queue order.
// Backtracking tries to place the current container on each truck in turn,
// recurses on the next list node, and undoes the placement if that fails.
//
// Pruning:
//   1. a truck is skipped if its remaining capacity cannot fit the current
//      container;
//   2. a branch is cut if the remaining weight on the linked list is larger
//      than the total remaining capacity of the trucks.
// Since all trucks are identical, two trucks with the same free space give
// the same sub-problem, so only one of them is tried (symmetry pruning).

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ---------------- Singly linked list of containers ----------------
struct Container {
    string id;
    int weight;
    Container* next;
    Container(const string& i, int w) : id(i), weight(w), next(nullptr) {}
};

class ContainerList {
public:
    Container* head;
    Container* tail;
    int totalWeight;

    ContainerList() : head(nullptr), tail(nullptr), totalWeight(0) {}
    ~ContainerList() {
        while (head) {
            Container* t = head;
            head = head->next;
            delete t;
        }
    }

    void append(const string& id, int w) {
        Container* c = new Container(id, w);
        if (!head) head = tail = c;
        else { tail->next = c; tail = c; }
        totalWeight += w;
    }

    void print() const {
        for (Container* c = head; c; c = c->next) {
            cout << c->id << "(" << c->weight << "t)";
            if (c->next) cout << " -> ";
        }
        cout << " -> NULL" << endl;
    }
};

// ---------------- Queue of trucks (array based, circular) ----------------
struct Truck {
    int number;
    int capacity;
};

class TruckQueue {
private:
    Truck data[50];
    int frontIdx, count;

public:
    TruckQueue() : frontIdx(0), count(0) {}
    bool isEmpty() const { return count == 0; }
    int size() const { return count; }
    void enqueue(const Truck& t) {
        data[(frontIdx + count) % 50] = t;
        count++;
    }
    Truck dequeue() {
        Truck t = data[frontIdx];
        frontIdx = (frontIdx + 1) % 50;
        count--;
        return t;
    }
    // total capacity of every truck still waiting in the queue
    int totalCapacity() const {
        int s = 0;
        for (int i = 0; i < count; i++) s += data[(frontIdx + i) % 50].capacity;
        return s;
    }
};

// ---------------- Backtracking solver ----------------
struct Load {
    int truckNumber;
    int capacity;
    int used;
    vector<string> ids;
};

class ConvoyPlanner {
private:
    vector<Load> dock;       // trucks taken off the queue, in queue order
    long callCount;
    long pruneCount;
    long backtrackCount;

    int freeCapacity() const {
        int f = 0;
        for (const Load& l : dock) f += l.capacity - l.used;
        return f;
    }

    // node      : current container on the conveyor (linked list)
    // remWeight : total weight of `node` and everything after it
    bool solve(Container* node, int remWeight) {
        callCount++;
        if (node == nullptr) return true;                // every container loaded

        // Pruning rule 2: remaining cargo is heavier than the remaining
        // capacity of all trucks -> this branch can never succeed
        if (remWeight > freeCapacity()) {
            pruneCount++;
            return false;
        }

        vector<int> triedFree;                           // skip identical choices
        for (size_t i = 0; i < dock.size(); i++) {
            int freeCap = dock[i].capacity - dock[i].used;

            // Pruning rule 1: this truck cannot fit the current container
            if (node->weight > freeCap) {
                pruneCount++;
                continue;
            }
            // Trucks are identical: two trucks with the same free space lead
            // to the same sub-problem, so only the first one is explored
            bool seen = false;
            for (int f : triedFree) if (f == freeCap) seen = true;
            if (seen) continue;
            triedFree.push_back(freeCap);

            dock[i].used += node->weight;                // choose
            dock[i].ids.push_back(node->id);
            if (solve(node->next, remWeight - node->weight)) return true;
            dock[i].ids.pop_back();                      // undo (backtrack)
            dock[i].used -= node->weight;
            backtrackCount++;
        }
        return false;
    }

public:
    void plan(const string& title, ContainerList& list, TruckQueue q) {
        cout << "------------------------------------------------------------" << endl;
        cout << title << endl;
        cout << "Conveyor : ";
        list.print();
        cout << "Trucks   : " << q.size() << " in queue, total capacity "
             << q.totalCapacity() << "t | Cargo weight: " << list.totalWeight << "t" << endl;

        // trucks pull up to the loading bays in the order they wait in the queue
        dock.clear();
        while (!q.isEmpty()) {
            Truck t = q.dequeue();
            dock.push_back({t.number, t.capacity, 0, {}});
        }

        callCount = pruneCount = backtrackCount = 0;
        bool ok = solve(list.head, list.totalWeight);

        if (ok) {
            cout << "Result   : All containers loaded." << endl;
            for (const Load& l : dock) {
                cout << "   Truck " << l.truckNumber << " [" << l.used << "/"
                     << l.capacity << "t] : ";
                if (l.ids.empty()) cout << "(empty)";
                for (size_t i = 0; i < l.ids.size(); i++)
                    cout << l.ids[i] << (i + 1 < l.ids.size() ? ", " : "");
                cout << endl;
            }
        } else {
            cout << "Result   : Insufficient truck capacity." << endl;
        }
        cout << "Recursive calls: " << callCount << " | Branches pruned: " << pruneCount
             << " | Backtracks: " << backtrackCount << endl;
    }
};

TruckQueue makeTrucks(int n, int W) {
    TruckQueue q;
    for (int i = 1; i <= n; i++) q.enqueue({i, W});
    return q;
}

int main() {
    cout << "===== Task 1: Freight Convoy Partitioning (Linked List + Queue) =====" << endl;
    ConvoyPlanner planner;

    // Case 1: feasible, cargo 28t over 30t of trucks
    ContainerList c1;
    int w1[] = {4, 3, 5, 2, 6, 1, 3, 4};
    for (int i = 0; i < 8; i++) c1.append("C" + to_string(i + 1), w1[i]);
    planner.plan("Case 1: W = 10, 3 trucks", c1, makeTrucks(3, 10));

    // Case 2: the first placements fail, backtracking finds a perfect split
    ContainerList c2;
    int w2[] = {4, 4, 3, 3, 3, 3};
    for (int i = 0; i < 6; i++) c2.append("C" + to_string(i + 1), w2[i]);
    planner.plan("Case 2: W = 10, 2 trucks", c2, makeTrucks(2, 10));

    // Case 3: total weight fits (20 <= 20) but no valid packing exists
    ContainerList c3;
    int w3[] = {7, 7, 6};
    for (int i = 0; i < 3; i++) c3.append("C" + to_string(i + 1), w3[i]);
    planner.plan("Case 3: W = 10, 2 trucks", c3, makeTrucks(2, 10));

    // Case 4: too little capacity overall -> pruned at the very first call
    ContainerList c4;
    int w4[] = {7, 8, 6, 9, 5};
    for (int i = 0; i < 5; i++) c4.append("C" + to_string(i + 1), w4[i]);
    planner.plan("Case 4: W = 12, 2 trucks", c4, makeTrucks(2, 12));

    return 0;
}
