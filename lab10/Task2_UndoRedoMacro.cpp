// Lab 10 - Task 2: IDE Undo/Redo Macro Synthesizer (Stack + Backtracking)
// Asad Naeem - 541495 - BSDS 3A
//
// Starting from S_start, find every sequence of at most K operations that
// produces S_target. Every recursive step push()es the chosen operation onto
// an explicit operation stack before recursing and pop()s it when
// backtracking (the "undo"). Any intermediate value below 0 or above M_max is
// rejected immediately (pruned).
//
// Division is treated as an exact atomic operation: "/2" is only allowed when
// the current value is divisible by 2, so every step can be undone exactly.

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Operation {
    char op;      // '+', '-', '*', '/'
    int value;

    bool apply(int x, int& result) const {
        switch (op) {
            case '+': result = x + value; return true;
            case '-': result = x - value; return true;
            case '*': result = x * value; return true;
            case '/':
                if (value == 0 || x % value != 0) return false;
                result = x / value;
                return true;
        }
        return false;
    }
    string str() const { return string(1, op) + to_string(value); }
};

// Simple array-based stack of operations
class OperationStack {
private:
    Operation data[64];
    int topIdx;

public:
    OperationStack() : topIdx(-1) {}
    void push(const Operation& o) { data[++topIdx] = o; }
    Operation pop() { return data[topIdx--]; }
    bool isEmpty() const { return topIdx == -1; }
    int size() const { return topIdx + 1; }
    const Operation& at(int i) const { return data[i]; }   // bottom = 0
};

class MacroSynthesizer {
private:
    int target, K, Mmax;
    vector<Operation> ops;
    OperationStack stack;
    int solutions;
    long calls, pruned;
    bool trace;
    int start;

    void printSequence() const {
        int v = start;
        cout << "   " << (solutions < 10 ? " " : "") << solutions << ") ";
        for (int i = 0; i < stack.size(); i++) cout << stack.at(i).str() << " ";
        for (int i = stack.size(); i < K; i++) cout << "   ";
        cout << " : " << v;
        for (int i = 0; i < stack.size(); i++) {
            stack.at(i).apply(v, v);
            cout << " -> " << v;
        }
        cout << endl;
    }

    void search(int value) {
        calls++;
        if (!stack.isEmpty() && value == target) {
            solutions++;
            printSequence();
        }
        if (stack.size() == K) return;

        for (const Operation& o : ops) {
            int next;
            if (!o.apply(value, next) || next < 0 || next > Mmax) {
                pruned++;                         // invalid / out of bounds
                continue;
            }
            stack.push(o);                        // do
            if (trace) cout << "   push " << o.str() << "  value=" << next
                            << "  depth=" << stack.size() << endl;
            search(next);
            Operation undone = stack.pop();       // undo
            if (trace) cout << "   pop  " << undone.str() << "  back to " << value << endl;
        }
    }

public:
    void run(int sStart, int sTarget, int k, int mMax, const vector<Operation>& allowed,
             bool showTrace = false) {
        start = sStart; target = sTarget; K = k; Mmax = mMax; ops = allowed;
        solutions = 0; calls = 0; pruned = 0; trace = showTrace;

        cout << "S_start = " << start << ", S_target = " << target
             << ", K = " << K << ", M_max = " << Mmax << ", ops = { ";
        for (const Operation& o : ops) cout << o.str() << " ";
        cout << "}" << endl;
        search(start);
        if (solutions == 0) cout << "   No valid sequence exists." << endl;
        cout << "   Total sequences: " << solutions << " | recursive calls: " << calls
             << " | pruned moves: " << pruned << endl << endl;
    }
};

int main() {
    cout << "===== Task 2: Undo/Redo Macro Synthesizer (Stack + Backtracking) =====" << endl << endl;
    vector<Operation> ops = {{'+', 3}, {'*', 2}, {'-', 5}, {'/', 2}};
    MacroSynthesizer m;

    cout << "Example 1 (with push/pop trace):" << endl;
    m.run(4, 7, 2, 20, ops, true);

    cout << "Example 2:" << endl;
    m.run(5, 16, 4, 40, ops);

    cout << "Example 3:" << endl;
    m.run(2, 9, 4, 30, ops);

    cout << "Example 4 (unreachable within K):" << endl;
    m.run(1, 50, 3, 60, ops);

    return 0;
}
