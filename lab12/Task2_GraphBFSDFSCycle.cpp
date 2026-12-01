// Lab 12 - Task 2: Graph Construction, BFS/DFS Traversal and Cycle Detection
// Asad Naeem - 541495 - BSDS 3A
// Undirected graph stored as an adjacency list. The user enters the starting
// vertex. A cycle exists if DFS reaches an already visited vertex that is not
// the parent of the current vertex (checked over every component).
#include <iostream>
#include <list>
#include <queue>
#include <string>
#include <vector>
using namespace std;

class Graph {
    int N;
    vector<list<int>> adj;

    void dfs(int u, vector<bool>& seen, vector<int>& order) const {
        seen[u] = true;
        order.push_back(u);
        for (int v : adj[u])
            if (!seen[v]) dfs(v, seen, order);
    }

    bool hasCycleDFS(int u, int parent, vector<bool>& seen) const {
        seen[u] = true;
        for (int v : adj[u]) {
            if (!seen[v]) {
                if (hasCycleDFS(v, u, seen)) return true;
            } else if (v != parent) {
                return true;            // back edge to a non-parent vertex
            }
        }
        return false;
    }

public:
    Graph(int n) : N(n), adj(n) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int size() const { return N; }

    void printAdjList() const {
        cout << "Adjacency List:" << endl;
        for (int u = 0; u < N; u++) {
            cout << "   " << u << " -> ";
            if (adj[u].empty()) cout << "(none)";
            for (int v : adj[u]) cout << v << " ";
            cout << endl;
        }
    }

    vector<int> BFS(int s) const {
        vector<bool> seen(N, false);
        vector<int> order;
        queue<int> q;
        seen[s] = true;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (int v : adj[u])
                if (!seen[v]) { seen[v] = true; q.push(v); }
        }
        return order;
    }

    vector<int> DFS(int s) const {
        vector<bool> seen(N, false);
        vector<int> order;
        dfs(s, seen, order);
        return order;
    }

    bool hasCycle() const {
        vector<bool> seen(N, false);
        for (int u = 0; u < N; u++)
            if (!seen[u] && hasCycleDFS(u, -1, seen)) return true;
        return false;
    }
};

void printOrder(const string& name, const vector<int>& order) {
    cout << name << " visit order: ";
    for (size_t i = 0; i < order.size(); i++)
        cout << order[i] << (i + 1 < order.size() ? " -> " : "");
    cout << endl;
}

void analyse(const string& title, Graph& g, const vector<pair<int, int>>& edges) {
    cout << "------------------------------------------------------------" << endl;
    cout << title << endl;
    cout << "N = " << g.size() << ", E = " << edges.size() << ", edges: ";
    for (auto& e : edges) {
        g.addEdge(e.first, e.second);
        cout << "(" << e.first << "," << e.second << ") ";
    }
    cout << endl;
    g.printAdjList();

    int start;
    while (true) {
        cout << "Enter starting vertex (0-" << g.size() - 1 << "): ";
        if (!(cin >> start)) { cout << endl << "Invalid input." << endl; return; }
        if (start >= 0 && start < g.size()) break;
        cout << "Vertex out of range, try again." << endl;
    }

    printOrder("BFS", g.BFS(start));
    printOrder("DFS", g.DFS(start));
    cout << ">> " << (g.hasCycle() ? "Cycle Detected in Graph" : "No Cycle Found in Graph") << endl;
}

int main() {
    cout << "===== Task 2: Graph Construction, BFS/DFS and Cycle Detection =====" << endl;

    Graph g1(6);
    analyse("Graph 1", g1, {{0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}, {4, 5}});

    Graph g2(7);
    analyse("Graph 2 (a tree plus an isolated vertex)", g2, {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}});

    return 0;
}
