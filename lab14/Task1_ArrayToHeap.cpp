// Lab 14 (OEL) - Task 1: Convert an array into a Min-Heap or Max-Heap in place
// Asad Naeem - 541495 - BSDS 3A
//
// No heap libraries are used. Two methods are implemented:
//   1. Heapify-down (bottom-up build): sift down every node from the last
//      non-leaf node (n/2 - 1) up to the root.            Time O(n)
//   2. Repeated insertion: grow the heap one element at a time inside the
//      same array and sift each new element up.          Time O(n log n)
// Both work in place, so the extra space is O(1).
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// true if a should be above b in the heap
bool higher(int a, int b, bool minHeap) { return minHeap ? a < b : a > b; }

void siftDown(vector<int>& a, int n, int i, bool minHeap, int& swaps) {
    while (true) {
        int best = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && higher(a[l], a[best], minHeap)) best = l;
        if (r < n && higher(a[r], a[best], minHeap)) best = r;
        if (best == i) return;
        swap(a[i], a[best]);
        swaps++;
        i = best;
    }
}

void siftUp(vector<int>& a, int i, bool minHeap, int& swaps) {
    while (i > 0 && higher(a[i], a[(i - 1) / 2], minHeap)) {
        swap(a[i], a[(i - 1) / 2]);
        swaps++;
        i = (i - 1) / 2;
    }
}

int buildHeapifyDown(vector<int>& a, bool minHeap) {
    int swaps = 0, n = a.size();
    for (int i = n / 2 - 1; i >= 0; i--) siftDown(a, n, i, minHeap, swaps);
    return swaps;
}

int buildByInsertion(vector<int>& a, bool minHeap) {
    int swaps = 0;
    // a[0..i-1] is already a heap; "insert" a[i] by sifting it up
    for (size_t i = 1; i < a.size(); i++) siftUp(a, i, minHeap, swaps);
    return swaps;
}

bool isHeap(const vector<int>& a, bool minHeap) {
    for (size_t i = 1; i < a.size(); i++)
        if (higher(a[i], a[(i - 1) / 2], minHeap)) return false;
    return true;
}

void printArray(const string& label, const vector<int>& a) {
    cout << label << "[ ";
    for (int x : a) cout << x << " ";
    cout << "]" << endl;
}

// print the heap level by level
void printLevels(const vector<int>& a) {
    size_t start = 0, width = 1;
    int level = 0;
    while (start < a.size()) {
        cout << "   Level " << level++ << ": ";
        for (size_t i = start; i < a.size() && i < start + width; i++) cout << a[i] << " ";
        cout << endl;
        start += width;
        width *= 2;
    }
}

// ---------- input helpers (re-ask until valid) ----------
int readInt(const string& prompt, int lo, int hi) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) exit(0);
        stringstream ss(line);
        int x;
        string extra;
        if (ss >> x && !(ss >> extra) && x >= lo && x <= hi) return x;
        cout << "   Invalid input, enter a whole number from " << lo << " to " << hi << "." << endl;
    }
}

vector<int> readArray(int n) {
    string line;
    while (true) {
        cout << "Enter " << n << " integers separated by spaces [elements]: ";
        if (!getline(cin, line)) exit(0);
        stringstream ss(line);
        vector<int> a;
        int x;
        while (ss >> x) a.push_back(x);
        if ((int)a.size() == n && ss.eof()) return a;
        cout << "   Please enter exactly " << n << " integers." << endl;
    }
}

int main() {
    cout << "===== Task 1: Convert an Array into a Heap (in place) =====" << endl;
    while (true) {
        cout << endl;
        int n = readInt("Enter number of elements [n]: ", 1, 100);
        vector<int> a = readArray(n);
        int type = readInt("Heap type: 1 = Min-Heap, 2 = Max-Heap [choice]: ", 1, 2);
        int method = readInt("Method: 1 = Heapify-down, 2 = Repeated insertion [method]: ", 1, 2);
        bool minHeap = (type == 1);

        printArray("Original array : ", a);
        int swaps = (method == 1) ? buildHeapifyDown(a, minHeap) : buildByInsertion(a, minHeap);
        printArray(string(minHeap ? "Min-Heap" : "Max-Heap") + " array: ", a);
        cout << "Method used    : " << (method == 1 ? "Heapify-down from last non-leaf node (O(n))"
                                                    : "Repeated insertion with sift-up (O(n log n))") << endl;
        cout << "Swaps made     : " << swaps << endl;
        cout << "Heap as a tree :" << endl;
        printLevels(a);
        cout << "Verification   : " << (isHeap(a, minHeap) ? "valid " : "INVALID ")
             << (minHeap ? "Min-Heap" : "Max-Heap") << endl;

        int again = readInt("Convert another array? 1 = Yes, 0 = No [again]: ", 0, 1);
        if (!again) break;
    }
    cout << "Goodbye." << endl;
    return 0;
}
