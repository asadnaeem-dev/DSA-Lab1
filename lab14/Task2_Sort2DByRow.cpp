// Lab 14 (OEL) - Task 2: Sort the columns of a 2D array by one chosen row
// Asad Naeem - 541495 - BSDS 3A
//
// Instead of moving elements one by one, the program sorts an array of column
// indices by the values in the chosen row (stable insertion sort), then builds
// the result by copying whole columns in that order. Every column stays intact;
// only the order of the columns changes. Equal values keep their original order.
// Time O(c^2 + r*c) for r rows and c columns, extra space O(r*c).
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

typedef vector<vector<int>> Matrix;

// returns the column order: order[k] = which original column goes to position k
vector<int> columnOrder(const Matrix& m, int row, bool ascending) {
    int cols = m[0].size();
    vector<int> order(cols);
    for (int c = 0; c < cols; c++) order[c] = c;
    for (int i = 1; i < cols; i++) {                 // stable insertion sort
        int key = order[i], j = i - 1;
        while (j >= 0 && (ascending ? m[row][order[j]] > m[row][key]
                                    : m[row][order[j]] < m[row][key])) {
            order[j + 1] = order[j];
            j--;
        }
        order[j + 1] = key;
    }
    return order;
}

Matrix sortByRow(const Matrix& m, int row, bool ascending, vector<int>& order) {
    order = columnOrder(m, row, ascending);
    Matrix out(m.size(), vector<int>(m[0].size()));
    for (size_t k = 0; k < order.size(); k++)
        for (size_t r = 0; r < m.size(); r++) out[r][k] = m[r][order[k]];
    return out;
}

void print(const string& title, const Matrix& m, int markRow) {
    cout << title << endl;
    for (size_t r = 0; r < m.size(); r++) {
        cout << "   ";
        for (int x : m[r]) {
            string s = to_string(x);
            cout << string(s.size() < 5 ? 5 - s.size() : 0, ' ') << s;
        }
        if ((int)r == markRow) cout << "   <- sort row";
        cout << endl;
    }
}

// ---------- input helpers (re-ask until valid) ----------
string readLine(const string& prompt) {
    string line;
    cout << prompt;
    if (!getline(cin, line)) exit(0);
    return line;
}

int readInt(const string& prompt, int lo, int hi) {
    while (true) {
        stringstream ss(readLine(prompt));
        int x;
        string extra;
        if (ss >> x && !(ss >> extra) && x >= lo && x <= hi) return x;
        cout << "   Invalid input, enter a whole number from " << lo << " to " << hi << "." << endl;
    }
}

vector<int> readRow(int r, int cols) {
    while (true) {
        stringstream ss(readLine("Row " + to_string(r) + " (" + to_string(cols) + " integers) [row]: "));
        vector<int> v;
        int x;
        while (ss >> x) v.push_back(x);
        if ((int)v.size() == cols && ss.eof()) return v;
        cout << "   Please enter exactly " << cols << " integers." << endl;
    }
}

bool readOrder() {
    while (true) {
        string s = readLine("Sorting order: A = ascending, D = descending [order]: ");
        if (s == "A" || s == "a") return true;
        if (s == "D" || s == "d") return false;
        cout << "   Please enter A or D." << endl;
    }
}

int main() {
    cout << "===== Task 2: Sort a 2D Array's Columns Based on a Given Row =====" << endl;
    while (true) {
        cout << endl;
        int rows = readInt("Enter number of rows [rows]: ", 1, 20);
        int cols = readInt("Enter number of columns [cols]: ", 1, 20);
        Matrix m(rows);
        for (int r = 0; r < rows; r++) m[r] = readRow(r, cols);
        int row = readInt("Row index to sort by (0-" + to_string(rows - 1) + ") [index]: ", 0, rows - 1);
        bool asc = readOrder();

        cout << endl;
        print("Original array:", m, row);
        vector<int> order;
        Matrix sorted = sortByRow(m, row, asc, order);
        cout << "New column order (original indices): ";
        for (int c : order) cout << c << " ";
        cout << endl;
        print(string("Sorted array (row ") + to_string(row) + ", " + (asc ? "ascending" : "descending") + "):",
              sorted, row);

        int again = readInt("Sort another array? 1 = Yes, 0 = No [again]: ", 0, 1);
        if (!again) break;
    }
    cout << "Goodbye." << endl;
    return 0;
}
