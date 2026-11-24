// Lab 11 - Task 2: Merge k sorted linked lists using a binary (min) heap
// Asad Naeem - 541495 - BSDS 3A
// The heap holds the current head of every list. Popping the smallest node and
// pushing its successor gives O(N log k) for N total nodes.
#include <iostream>
#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v) : val(v), next(nullptr) {}
};

class MinHeap {
    vector<ListNode*> a;
    void up(int i) {
        while (i > 0 && a[i]->val < a[(i - 1) / 2]->val) {
            swap(a[i], a[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }
    void down(int i) {
        int n = a.size();
        while (true) {
            int s = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && a[l]->val < a[s]->val) s = l;
            if (r < n && a[r]->val < a[s]->val) s = r;
            if (s == i) return;
            swap(a[i], a[s]);
            i = s;
        }
    }
public:
    void push(ListNode* n) { a.push_back(n); up(a.size() - 1); }
    ListNode* pop() {
        ListNode* t = a[0];
        a[0] = a.back();
        a.pop_back();
        if (!a.empty()) down(0);
        return t;
    }
    bool empty() const { return a.empty(); }
};

ListNode* build(const vector<int>& v) {
    ListNode dummy(0), *t = &dummy;
    for (int x : v) { t->next = new ListNode(x); t = t->next; }
    return dummy.next;
}

void print(ListNode* h) {
    cout << "[";
    for (; h; h = h->next) cout << h->val << (h->next ? " -> " : "");
    cout << "]" << endl;
}

ListNode* mergeKLists(vector<ListNode*>& lists) {
    MinHeap heap;
    for (ListNode* h : lists) if (h) heap.push(h);
    ListNode dummy(0), *tail = &dummy;
    while (!heap.empty()) {
        ListNode* n = heap.pop();
        tail->next = n;
        tail = n;
        if (n->next) heap.push(n->next);
    }
    return dummy.next;
}

void run(const vector<vector<int>>& data) {
    vector<ListNode*> lists;
    for (size_t i = 0; i < data.size(); i++) {
        lists.push_back(build(data[i]));
        cout << "   List " << i + 1 << ": ";
        print(lists.back());
    }
    ListNode* merged = mergeKLists(lists);
    cout << "   Merged : ";
    print(merged);
    while (merged) { ListNode* t = merged; merged = merged->next; delete t; }
    cout << endl;
}

int main() {
    cout << "===== Task 2: Merge k Sorted Linked Lists using Binary Heap =====" << endl << endl;
    cout << "Example 1 (k = 3):" << endl;
    run({{1, 4, 5}, {1, 3, 4}, {2, 6}});
    cout << "Example 2 (k = 4, one empty list):" << endl;
    run({{3, 9, 15}, {}, {1, 7, 20, 22}, {5, 8}});
    cout << "Example 3 (k = 0):" << endl;
    run({});
    return 0;
}
