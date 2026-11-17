// Lab 10 - Task 3: Hierarchical Cloud Budget & Audit Path Finder (Binary Tree & BST)
// Asad Naeem - 541495 - BSDS 3A
//
// Each BST node is a microservice (serviceID, monthlyCost), ordered by cost.
//
// Part A: every downward path (any node -> any descendant, including a single
//         node) whose costs sum to B. A vector is used as a stack holding the
//         current root-to-node path: push on the way down, pop on the way back.
//         At each node, every suffix of the path that ends at this node is a
//         downward path, so we check those sums.
//
// Part B: every subset of nodes whose costs sum to B. The search follows the
//         BST order (inorder = ascending cost). When currentSum + node->cost > B,
//         node and EVERYTHING after it in inorder (its right subtree and the
//         larger ancestors) can only make the sum bigger, so the right-subtree
//         traversal is pruned immediately.

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Service {
    string serviceID;
    int monthlyCost;
    Service* left;
    Service* right;
    Service(const string& id, int c) : serviceID(id), monthlyCost(c), left(nullptr), right(nullptr) {}
};

class CloudBST {
private:
    Service* root;

    Service* insert(Service* n, const string& id, int cost) {
        if (!n) return new Service(id, cost);
        if (cost < n->monthlyCost) n->left = insert(n->left, id, cost);
        else if (cost > n->monthlyCost) n->right = insert(n->right, id, cost);
        return n;
    }

    void destroy(Service* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    void printTree(Service* n, const string& prefix, bool isLeft, bool isRoot) const {
        if (!n) return;
        cout << prefix << (isRoot ? "" : (isLeft ? "|-L- " : "`-R- "))
             << n->serviceID << " ($" << n->monthlyCost << ")" << endl;
        string childPrefix = prefix + (isRoot ? "" : (isLeft ? "|    " : "     "));
        bool hasRight = n->right != nullptr;
        if (n->left) printTree(n->left, childPrefix, hasRight, false);
        if (n->right) printTree(n->right, childPrefix, false, false);
    }

    // ---------------- Part A ----------------
    void pathSearch(Service* n, int B, vector<Service*>& path, int& count) const {
        if (!n) return;
        path.push_back(n);                                   // push

        // check every downward path that ends at n
        int sum = 0;
        for (int i = (int)path.size() - 1; i >= 0; i--) {
            sum += path[i]->monthlyCost;
            if (sum == B) {
                count++;
                cout << "   " << count << ") ";
                for (size_t j = i; j < path.size(); j++)
                    cout << path[j]->serviceID << "($" << path[j]->monthlyCost << ")"
                         << (j + 1 < path.size() ? " -> " : "");
                cout << endl;
            }
        }

        pathSearch(n->left, B, path, count);
        pathSearch(n->right, B, path, count);
        path.pop_back();                                     // pop (backtrack)
    }

    // ---------------- Part B ----------------
    void inorder(Service* n, vector<Service*>& out) const {
        if (!n) return;
        inorder(n->left, out);
        out.push_back(n);
        inorder(n->right, out);
    }

    void subsetSearch(const vector<Service*>& nodes, int i, int sum, int B,
                      vector<Service*>& chosen, int& count, long& calls, long& prunes) const {
        calls++;
        if (sum == B) {
            count++;
            cout << "   " << (count < 10 ? " " : "") << count << ") { ";
            for (size_t j = 0; j < chosen.size(); j++)
                cout << chosen[j]->serviceID << (j + 1 < chosen.size() ? ", " : "");
            cout << " }  = ";
            for (size_t j = 0; j < chosen.size(); j++)
                cout << chosen[j]->monthlyCost << (j + 1 < chosen.size() ? " + " : "");
            cout << endl;
            return;               // costs are positive: adding more only overshoots
        }
        for (int k = i; k < (int)nodes.size(); k++) {
            if (sum + nodes[k]->monthlyCost > B) {
                // BST pruning: nodes[k] and all larger nodes (its right subtree
                // and the ancestors to the right) would overshoot B.
                prunes++;
                break;
            }
            chosen.push_back(nodes[k]);
            subsetSearch(nodes, k + 1, sum + nodes[k]->monthlyCost, B, chosen, count, calls, prunes);
            chosen.pop_back();
        }
    }

public:
    CloudBST() : root(nullptr) {}
    ~CloudBST() { destroy(root); }

    void insert(const string& id, int cost) { root = insert(root, id, cost); }

    void display() const { printTree(root, "   ", false, true); }

    void findDownwardPaths(int B) const {
        cout << "Part A - downward paths with total cost $" << B << ":" << endl;
        vector<Service*> path;
        int count = 0;
        pathSearch(root, B, path, count);
        if (count == 0) cout << "   None found." << endl;
        cout << "   Paths found: " << count << endl;
    }

    void findSubsets(int B) const {
        cout << "Part B - subsets of services with total cost $" << B << ":" << endl;
        vector<Service*> nodes, chosen;
        inorder(root, nodes);
        int count = 0;
        long calls = 0, prunes = 0;
        subsetSearch(nodes, 0, 0, B, chosen, count, calls, prunes);
        if (count == 0) cout << "   None found." << endl;
        cout << "   Subsets found: " << count << " | recursive calls: " << calls
             << " | right-subtree prunes: " << prunes << endl;
    }
};

int main() {
    cout << "===== Task 3: Cloud Budget & Audit Path Finder (BST) =====" << endl << endl;

    CloudBST bst;
    string ids[] = {"Auth", "Cache", "Search", "Logs", "Mail", "Pay", "Video",
                    "DNS", "Queue", "Notify", "Media"};
    int costs[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45};
    for (int i = 0; i < 11; i++) bst.insert(ids[i], costs[i]);

    cout << "Service cost BST (ordered by monthlyCost):" << endl;
    bst.display();
    cout << endl;

    int budgets[] = {100, 75};
    for (int B : budgets) {
        cout << "================ Target budget B = $" << B << " ================" << endl;
        bst.findDownwardPaths(B);
        cout << endl;
        bst.findSubsets(B);
        cout << endl;
    }
    return 0;
}
