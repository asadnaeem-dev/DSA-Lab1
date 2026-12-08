// Lab 13 - Task 2: Student Result Processing (Bubble, Selection, Insertion Sort)
// Asad Naeem - 541495 - BSDS 3A
// Students are stored in an array of structures and sorted in DESCENDING order
// of marks on three separate copies. Comparisons = mark comparisons; swaps =
// element exchanges (for insertion sort every shift of an element counts as one).
#include <iomanip>
#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    int marks;
};

const int N = 8;

struct Stats {
    long comparisons = 0, swaps = 0;
};

void printList(const string& title, const Student s[]) {
    cout << title << endl;
    for (int i = 0; i < N; i++)
        cout << "   " << i + 1 << ". " << left << setw(8) << s[i].name << right << setw(4) << s[i].marks << endl;
}

Stats bubbleSort(Student a[]) {
    Stats st;
    for (int i = 0; i < N - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < N - 1 - i; j++) {
            st.comparisons++;
            if (a[j].marks < a[j + 1].marks) {
                swap(a[j], a[j + 1]);
                st.swaps++;
                swapped = true;
            }
        }
        if (!swapped) break;          // already sorted
    }
    return st;
}

Stats selectionSort(Student a[]) {
    Stats st;
    for (int i = 0; i < N - 1; i++) {
        int best = i;
        for (int j = i + 1; j < N; j++) {
            st.comparisons++;
            if (a[j].marks > a[best].marks) best = j;
        }
        if (best != i) {
            swap(a[i], a[best]);
            st.swaps++;
        }
    }
    return st;
}

Stats insertionSort(Student a[]) {
    Stats st;
    for (int i = 1; i < N; i++) {
        Student key = a[i];
        int j = i - 1;
        while (j >= 0) {
            st.comparisons++;
            if (a[j].marks >= key.marks) break;
            a[j + 1] = a[j];           // shift
            st.swaps++;
            j--;
        }
        a[j + 1] = key;
    }
    return st;
}

int main() {
    cout << "===== Task 2: Student Result Sorting =====" << endl << endl;
    Student original[N] = {{"Ali", 72}, {"Sara", 88}, {"Hamza", 65}, {"Ayesha", 91},
                           {"Bilal", 54}, {"Zainab", 79}, {"Usman", 83}, {"Fatima", 60}};
    printList("Original (unsorted) list:", original);
    cout << endl;

    Student b[N], s[N], ins[N];
    for (int i = 0; i < N; i++) b[i] = s[i] = ins[i] = original[i];

    Stats sb = bubbleSort(b);
    Stats ss = selectionSort(s);
    Stats si = insertionSort(ins);

    printList("Bubble Sort (descending):", b);
    cout << "   Comparisons: " << sb.comparisons << " | Swaps: " << sb.swaps << endl << endl;
    printList("Selection Sort (descending):", s);
    cout << "   Comparisons: " << ss.comparisons << " | Swaps: " << ss.swaps << endl << endl;
    printList("Insertion Sort (descending):", ins);
    cout << "   Comparisons: " << si.comparisons << " | Swaps (shifts): " << si.swaps << endl << endl;

    cout << "Summary (N = " << N << ")" << endl;
    cout << "   Algorithm    Comparisons   Swaps" << endl;
    cout << "   Bubble       " << setw(11) << sb.comparisons << setw(8) << sb.swaps << endl;
    cout << "   Selection    " << setw(11) << ss.comparisons << setw(8) << ss.swaps << endl;
    cout << "   Insertion    " << setw(11) << si.comparisons << setw(8) << si.swaps << endl;

    auto minName = [&]() {
        long m = min(sb.swaps, min(ss.swaps, si.swaps));
        return m == ss.swaps ? "Selection Sort" : (m == si.swaps ? "Insertion Sort" : "Bubble Sort");
    };
    auto maxCmp = [&]() {
        long m = max(sb.comparisons, max(ss.comparisons, si.comparisons));
        return m == sb.comparisons ? "Bubble Sort" : (m == ss.comparisons ? "Selection Sort" : "Insertion Sort");
    };
    cout << endl << "Conclusion:" << endl;
    cout << "   Least swaps        : " << minName() << " (at most N-1 swaps, one per pass)" << endl;
    cout << "   Most comparisons   : " << maxCmp() << endl;
    cout << "   Preferred, small N : Insertion Sort - simple, few comparisons on" << endl;
    cout << "                        nearly sorted data, stable and in place." << endl;
    return 0;
}
