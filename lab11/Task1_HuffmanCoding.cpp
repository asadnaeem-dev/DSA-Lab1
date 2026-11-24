// Lab 11 - Task 1: Huffman codes using a binary (min) heap
// Asad Naeem - 541495 - BSDS 3A
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct HNode {
    char ch;
    int freq;
    int order;              // insertion order, breaks ties so output is stable
    HNode *left, *right;
    HNode(char c, int f, int o, HNode* l = nullptr, HNode* r = nullptr)
        : ch(c), freq(f), order(o), left(l), right(r) {}
};

// Array-based binary min-heap ordered by (freq, order)
class MinHeap {
    vector<HNode*> a;
    static bool less(HNode* x, HNode* y) {
        return x->freq != y->freq ? x->freq < y->freq : x->order < y->order;
    }
    void up(int i) {
        while (i > 0 && less(a[i], a[(i - 1) / 2])) {
            swap(a[i], a[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }
    void down(int i) {
        int n = a.size();
        while (true) {
            int s = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && less(a[l], a[s])) s = l;
            if (r < n && less(a[r], a[s])) s = r;
            if (s == i) return;
            swap(a[i], a[s]);
            i = s;
        }
    }
public:
    void push(HNode* n) { a.push_back(n); up(a.size() - 1); }
    HNode* pop() {
        HNode* top = a[0];
        a[0] = a.back();
        a.pop_back();
        if (!a.empty()) down(0);
        return top;
    }
    int size() const { return a.size(); }
};

void preorder(HNode* n, const string& code) {
    if (!n) return;
    if (!n->left && !n->right) {
        cout << "   " << n->ch << " (f=" << n->freq << ") : " << (code.empty() ? "0" : code) << endl;
        return;
    }
    preorder(n->left, code + "0");
    preorder(n->right, code + "1");
}

void destroy(HNode* n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

void huffman(const string& S, const vector<int>& f) {
    cout << "S = \"" << S << "\", f = { ";
    for (int x : f) cout << x << " ";
    cout << "}" << endl;

    MinHeap heap;
    int order = 0;
    for (size_t i = 0; i < S.size(); i++) heap.push(new HNode(S[i], f[i], order++));

    // repeatedly merge the two smallest trees
    while (heap.size() > 1) {
        HNode* l = heap.pop();
        HNode* r = heap.pop();
        heap.push(new HNode('$', l->freq + r->freq, order++, l, r));
    }
    HNode* root = heap.pop();
    cout << "Huffman codes (preorder traversal):" << endl;
    preorder(root, "");
    destroy(root);
    cout << endl;
}

int main() {
    cout << "===== Task 1: Huffman Coding using Binary Heap =====" << endl << endl;
    huffman("abcdef", {5, 9, 12, 13, 16, 45});
    huffman("qwerty", {2, 3, 7, 8, 10, 20});
    return 0;
}
