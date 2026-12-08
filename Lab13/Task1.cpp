
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <tuple>
using namespace std;

// ---------- Edge structure ----------
struct Edge {
    int u, v, w;
};

// ---------- Graph (adjacency list) ----------
class Graph {
public:
    int N;                                   // number of vertices
    vector<vector<pair<int,int>>> adj;       // adj[u] = list of (v, weight)

    explicit Graph(int n) : N(n), adj(n) {}

    // undirected graph -> store edge in both directions
    void addEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    void display() const {
        cout << "\nAdjacency List:\n";
        for (int u = 0; u < N; u++) {
            cout << "  " << u << " -> ";
            for (auto &p : adj[u])
                cout << "(" << p.first << ", w=" << p.second << ") ";
            cout << "\n";
        }
    }

    // Build unique edge list (u < v) from the adjacency list - needed by Kruskal
    vector<Edge> getEdgeList() const {
        vector<Edge> edges;
        for (int u = 0; u < N; u++)
            for (auto &p : adj[u])
                if (u < p.first)             // take each undirected edge only once
                    edges.push_back({u, p.first, p.second});
        return edges;
    }
};

// ---------- Disjoint Set Union (Union-Find) for Kruskal ----------
class DSU {
    vector<int> parent, rnk;
public:
    explicit DSU(int n) : parent(n), rnk(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {                         // with path compression
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    bool unite(int a, int b) {                // union by rank; false if already same set (cycle)
        a = find(a); b = find(b);
        if (a == b) return false;
        if (rnk[a] < rnk[b]) swap(a, b);
        parent[b] = a;
        if (rnk[a] == rnk[b]) rnk[a]++;
        return true;
    }
};

// ---------- Prim's Algorithm ----------
// returns MST edges, totalCost is filled by reference
vector<Edge> primMST(const Graph &g, long long &totalCost) {
    vector<Edge> mst;
    vector<bool> inMST(g.N, false);
    totalCost = 0;

    // min-heap of (weight, vertex, parent)
    typedef tuple<int,int,int> T;
    priority_queue<T, vector<T>, greater<T>> pq;

    pq.push(make_tuple(0, 0, -1));            // start from vertex 0, cost 0, no parent

    while (!pq.empty() && (int)mst.size() < g.N - 1) {
        int w, u, par;
        tie(w, u, par) = pq.top();
        pq.pop();

        if (inMST[u]) continue;               // already in tree -> skip (would form cycle)
        inMST[u] = true;

        if (par != -1) {                      // first vertex has no edge
            mst.push_back({par, u, w});
            totalCost += w;
        }
        for (auto &p : g.adj[u])              // push all edges leaving the new vertex
            if (!inMST[p.first])
                pq.push(make_tuple(p.second, p.first, u));
    }
    return mst;
}

// ---------- Kruskal's Algorithm ----------
vector<Edge> kruskalMST(const Graph &g, long long &totalCost) {
    vector<Edge> edges = g.getEdgeList();
    // sort by weight (ties broken by u,v so output is the same every run)
    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) {
        if (a.w != b.w) return a.w < b.w;
        if (a.u != b.u) return a.u < b.u;
        return a.v < b.v;
    });

    DSU dsu(g.N);
    vector<Edge> mst;
    totalCost = 0;

    for (const Edge &e : edges) {
        if (dsu.unite(e.u, e.v)) {            // different components -> safe to add
            mst.push_back(e);
            totalCost += e.w;
            if ((int)mst.size() == g.N - 1) break;
        }
    }
    return mst;
}

// ---------- Helpers ----------
void printMST(const vector<Edge> &mst, long long cost) {
    for (size_t i = 0; i < mst.size(); i++)
        cout << "  " << i + 1 << ". " << mst[i].u << " - " << mst[i].v
             << "   (weight " << mst[i].w << ")\n";
    cout << "  Total MST cost = " << cost << "\n";
}

// normalise (u,v) so that (2,5) and (5,2) are the same edge, then sort
vector<Edge> normalised(vector<Edge> v) {
    for (auto &e : v) if (e.u > e.v) swap(e.u, e.v);
    sort(v.begin(), v.end(), [](const Edge &a, const Edge &b) {
        if (a.u != b.u) return a.u < b.u;
        if (a.v != b.v) return a.v < b.v;
        return a.w < b.w;
    });
    return v;
}

bool sameEdgeSet(const vector<Edge> &a, const vector<Edge> &b) {
    vector<Edge> x = normalised(a), y = normalised(b);
    if (x.size() != y.size()) return false;
    for (size_t i = 0; i < x.size(); i++)
        if (x[i].u != y[i].u || x[i].v != y[i].v || x[i].w != y[i].w) return false;
    return true;
}

bool isConnected(const Graph &g) {            // simple DFS check
    vector<bool> vis(g.N, false);
    vector<int> st = {0};
    vis[0] = true;
    int count = 1;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        for (auto &p : g.adj[u])
            if (!vis[p.first]) { vis[p.first] = true; count++; st.push_back(p.first); }
    }
    return count == g.N;
}

int main() {
    int choice;
    cout << "=== Task 1: MST using Prim and Kruskal ===\n";
    cout << "1. Use sample graph\n2. Enter my own graph\nChoice: ";
    cin >> choice;

    int N, E;
    vector<Edge> input;

    if (choice == 2) {
        cout << "Enter number of vertices (0 .. N-1) and number of edges: ";
        cin >> N >> E;
        cout << "Enter each edge as: u v weight\n";
        for (int i = 0; i < E; i++) {
            Edge e;
            cin >> e.u >> e.v >> e.w;
            if (e.u < 0 || e.u >= N || e.v < 0 || e.v >= N) {
                cout << "Invalid vertex! Vertices must be between 0 and " << N - 1 << "\n";
                return 1;
            }
            input.push_back(e);
        }
    } else {
        N = 7; E = 11;
        input = { {0,1,7}, {0,3,5}, {1,2,8}, {1,3,9}, {1,4,7}, {2,4,5},
                  {3,4,15}, {3,5,6}, {4,5,8}, {4,6,9}, {5,6,11} };
    }

    // Step 1: build graph
    Graph g(N);
    for (auto &e : input) g.addEdge(e.u, e.v, e.w);
    g.display();

    if (!isConnected(g)) {
        cout << "\nGraph is NOT connected, so no spanning tree exists.\n";
        return 1;
    }

    // Step 2: Prim
    long long primCost, kruskalCost;
    vector<Edge> primEdges = primMST(g, primCost);
    cout << "\n--- Prim's Algorithm (start vertex 0) ---\n";
    printMST(primEdges, primCost);

    // Step 3: Kruskal
    vector<Edge> kruskalEdges = kruskalMST(g, kruskalCost);
    cout << "\n--- Kruskal's Algorithm (in order of selection) ---\n";
    printMST(kruskalEdges, kruskalCost);

    // Step 4: Compare
    cout << "\n--- Comparison ---\n";
    cout << "Same MST cost?      " << (primCost == kruskalCost ? "YES" : "NO")
         << "  (Prim = " << primCost << ", Kruskal = " << kruskalCost << ")\n";
    bool same = sameEdgeSet(primEdges, kruskalEdges);
    cout << "Identical edge set? " << (same ? "YES" : "NO") << "\n";
    if (!same)
        cout << "Note: edge sets can differ when equal-weight edges exist, "
                "but the total cost is always the same.\n";
    return 0;
}