// Lab 12 - Task 1: Self-healing AVL tree with top-k queries
// Asad Naeem - 541495 - BSDS 3A
// Every insert/delete rebalances with rotations; the tree is printed after each
// operation as root(left,right). Top-k queries: maximum, minimum, sum of top-k max.
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Node {
    int key, height;
    Node *left, *right;
    Node(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

class AVL {
    Node* root = nullptr;
    vector<string> log;    // rotations done during the last operation

    static int h(Node* n) { return n ? n->height : 0; }
    static int bal(Node* n) { return n ? h(n->left) - h(n->right) : 0; }
    static void fix(Node* n) { n->height = 1 + max(h(n->left), h(n->right)); }

    Node* rotR(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        fix(y); fix(x);
        return x;
    }
    Node* rotL(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        fix(x); fix(y);
        return y;
    }
    // heal the node if its balance factor is outside [-1, 1]
    Node* rebalance(Node* n) {
        fix(n);
        int b = bal(n);
        string at = " at " + to_string(n->key);
        if (b > 1) {
            if (bal(n->left) < 0) { log.push_back("LR" + at); n->left = rotL(n->left); }
            else log.push_back("LL" + at);
            return rotR(n);
        }
        if (b < -1) {
            if (bal(n->right) > 0) { log.push_back("RL" + at); n->right = rotR(n->right); }
            else log.push_back("RR" + at);
            return rotL(n);
        }
        return n;
    }
    Node* insert(Node* n, int k) {
        if (!n) return new Node(k);
        if (k < n->key) n->left = insert(n->left, k);
        else if (k > n->key) n->right = insert(n->right, k);
        else return n;
        return rebalance(n);
    }
    Node* erase(Node* n, int k) {
        if (!n) return n;
        if (k < n->key) n->left = erase(n->left, k);
        else if (k > n->key) n->right = erase(n->right, k);
        else {
            if (!n->left || !n->right) {
                Node* c = n->left ? n->left : n->right;
                delete n;
                return c;
            }
            Node* s = n->right;
            while (s->left) s = s->left;      // inorder successor
            n->key = s->key;
            n->right = erase(n->right, s->key);
        }
        return rebalance(n);
    }
    void str(Node* n, string& out) const {
        if (!n) { out += "-"; return; }
        out += to_string(n->key);
        if (n->left || n->right) {
            out += "(";
            str(n->left, out);
            out += ",";
            str(n->right, out);
            out += ")";
        }
    }
    // reverse inorder = descending, stop after k
    void largest(Node* n, int k, vector<int>& out) const {
        if (!n || (int)out.size() >= k) return;
        largest(n->right, k, out);
        if ((int)out.size() < k) out.push_back(n->key);
        largest(n->left, k, out);
    }
    void smallest(Node* n, int k, vector<int>& out) const {
        if (!n || (int)out.size() >= k) return;
        smallest(n->left, k, out);
        if ((int)out.size() < k) out.push_back(n->key);
        smallest(n->right, k, out);
    }
    void destroy(Node* n) { if (n) { destroy(n->left); destroy(n->right); delete n; } }

public:
    ~AVL() { destroy(root); }

    void print(const string& what) {
        string s;
        str(root, s);
        cout << "   " << what;
        for (size_t i = what.size(); i < 14; i++) cout << ' ';
        cout << "| ";
        if (log.empty()) cout << "balanced      ";
        else {
            string r;
            for (auto& x : log) r += x + " ";
            cout << r;
            for (size_t i = r.size(); i < 14; i++) cout << ' ';
        }
        cout << "| " << s << "  (h=" << h(root) << ")" << endl;
    }
    void insert(int k) { log.clear(); root = insert(root, k); print("insert " + to_string(k)); }
    void erase(int k) { log.clear(); root = erase(root, k); print("delete " + to_string(k)); }

    // criterion: "max", "min" or "sum"
    vector<int> topK(int k, const string& criterion) const {
        vector<int> out;
        if (criterion == "min") smallest(root, k, out);
        else largest(root, k, out);
        return out;
    }
};

void show(const AVL& t, int k, const string& c) {
    vector<int> v = t.topK(k, c);
    long sum = 0;
    cout << "   Top " << k << " (" << c << "): ";
    for (int x : v) { cout << x << " "; sum += x; }
    if (c == "sum") cout << " => sum = " << sum;
    cout << endl;
}

int main() {
    cout << "===== Task 1: AVL Tree with Top-k Queries =====" << endl << endl;
    cout << "Tree format: root(left,right), '-' = empty child" << endl;
    cout << "   operation     | rotation      | tree after healing" << endl;

    AVL t;
    int data[] = {50, 20, 10, 40, 30, 60, 70, 80, 65, 25};
    for (int x : data) t.insert(x);

    int k = 3;
    cout << endl << "Queries with k = " << k << ":" << endl;
    show(t, k, "max");
    show(t, k, "min");
    show(t, k, "sum");

    cout << endl << "Deleting the top " << k << " (maximum) elements:" << endl;
    for (int x : t.topK(k, "max")) t.erase(x);

    cout << endl << "Extra update: delete 50 (forces a rebalance at the root):" << endl;
    t.erase(50);

    cout << endl << "Queries after deletion:" << endl;
    show(t, k, "max");
    show(t, k, "sum");
    return 0;
}
