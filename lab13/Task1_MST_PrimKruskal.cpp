// Lab 13 - Task 1: Minimum Spanning Tree using Prim's and Kruskal's algorithms
// Asad Naeem - 541495 - BSDS 3A
// The weighted undirected graph is stored as an adjacency list.
// Prim grows the tree from vertex 0 using a min-priority queue.
// Kruskal sorts all edges by weight and joins components with Union-Find.
#include <algorithm>
#include <iostream>
#include <queue>
#include <set>
#include <vector>
using namespace std;

struct Edge {
    int u, v, w;
};

class Graph {
    int N;
    vector<vector<pair<int, int>>> adj;   // adj[u] = {(v, w), ...}
    vector<Edge> edges;

public:
    Graph(int n) : N(n), adj(n) {}

    void addEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
        edges.push_back({u, v, w});
    }

    void print() const {
        cout << "Adjacency List (neighbour, weight):" << endl;
        for (int u = 0; u < N; u++) {
            cout << "   " << u << " -> ";
            for (auto& p : adj[u]) cout << "(" << p.first << "," << p.second << ") ";
            cout << endl;
        }
    }

    vector<Edge> prim(int start = 0) const {
        vector<bool> inTree(N, false);
        vector<Edge> mst;
        // (weight, to, from); smallest weight on top
        priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<>> pq;
        inTree[start] = true;
        for (auto& p : adj[start]) pq.push({p.second, {p.first, start}});

        while (!pq.empty() && (int)mst.size() < N - 1) {
            int w = pq.top().first, v = pq.top().second.first, from = pq.top().second.second;
            pq.pop();
            if (inTree[v]) continue;            // would form a cycle
            inTree[v] = true;
            mst.push_back({from, v, w});
            for (auto& p : adj[v])
                if (!inTree[p.first]) pq.push({p.second, {p.first, v}});
        }
        return mst;
    }

    vector<Edge> kruskal() const {
        vector<int> parent(N), rnk(N, 0);
        for (int i = 0; i < N; i++) parent[i] = i;
        auto find = [&](int x) {
            while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
            return x;
        };

        vector<Edge> sorted = edges;
        stable_sort(sorted.begin(), sorted.end(), [](const Edge& a, const Edge& b) { return a.w < b.w; });

        vector<Edge> mst;
        for (const Edge& e : sorted) {
            int a = find(e.u), b = find(e.v);
            if (a == b) continue;               // same component -> cycle
            if (rnk[a] < rnk[b]) swap(a, b);
            parent[b] = a;
            if (rnk[a] == rnk[b]) rnk[a]++;
            mst.push_back(e);
            if ((int)mst.size() == N - 1) break;
        }
        return mst;
    }
};

int printMST(const string& name, const vector<Edge>& mst) {
    int total = 0;
    cout << name << " - edges in the order selected:" << endl;
    for (size_t i = 0; i < mst.size(); i++) {
        cout << "   " << i + 1 << ". " << mst[i].u << " - " << mst[i].v << "  (w = " << mst[i].w << ")" << endl;
        total += mst[i].w;
    }
    cout << "   Total MST cost = " << total << endl;
    return total;
}

set<pair<int, int>> edgeSet(const vector<Edge>& mst) {
    set<pair<int, int>> s;
    for (const Edge& e : mst) s.insert({min(e.u, e.v), max(e.u, e.v)});
    return s;
}

void run(const string& title, int n, const vector<Edge>& list) {
    cout << "------------------------------------------------------------" << endl;
    cout << title << " (N = " << n << ", E = " << list.size() << ")" << endl;
    Graph g(n);
    for (const Edge& e : list) g.addEdge(e.u, e.v, e.w);
    g.print();
    cout << endl;

    vector<Edge> p = g.prim(0), k = g.kruskal();
    int cp = printMST("Prim's Algorithm (start = 0)", p);
    int ck = printMST("Kruskal's Algorithm", k);

    cout << "Comparison:" << endl;
    cout << "   MST cost same?      " << (cp == ck ? "Yes" : "No") << " (" << cp << " vs " << ck << ")" << endl;
    cout << "   Edge sets identical? " << (edgeSet(p) == edgeSet(k) ? "Yes" : "No - different edges, same cost") << endl;
}

int main() {
    cout << "===== Task 1: MST using Prim's and Kruskal's Algorithms =====" << endl;
    run("Graph 1", 6, {{0, 1, 4}, {0, 2, 3}, {1, 2, 1}, {1, 3, 2}, {2, 3, 4},
                       {3, 4, 2}, {4, 5, 6}, {3, 5, 5}});
    // equal weights let the two algorithms pick different (equally cheap) edges
    run("Graph 2 (with equal weights)", 5, {{0, 1, 2}, {1, 2, 2}, {0, 2, 2}, {1, 3, 3},
                                             {2, 4, 3}, {3, 4, 3}});
    return 0;
}
