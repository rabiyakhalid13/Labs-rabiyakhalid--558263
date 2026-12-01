#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int N;                          // number of vertices
vector<vector<int>> adj;        // adjacency list: adj[u] = neighbours of u
vector<bool> visited;           // used by DFS
bool cycle = false;             // set to true when DFS finds a cycle

// Print the adjacency list
void printGraph() {
    cout << "\nAdjacency List:\n";
    for (int u = 0; u < N; u++) {
        cout << u << " -> ";
        for (int v : adj[u]) cout << v << " ";
        cout << "\n";
    }
}

// BFS: visit nearest vertices first, using a queue
void bfs(int start) {
    vector<bool> seen(N, false);
    queue<int> q;

    seen[start] = true;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << u << " ";
        for (int v : adj[u]) {
            if (!seen[v]) {         // mark when pushing, so no vertex enters twice
                seen[v] = true;
                q.push(v);
            }
        }
    }
}

// DFS: go as deep as possible first (recursion)
// It also detects cycles: if a neighbour is already visited and it is
// not the vertex we came from (parent), then there is a cycle.
void dfs(int u, int parent, bool show) {
    visited[u] = true;
    if (show) cout << u << " ";

    for (int v : adj[u]) {
        if (!visited[v])
            dfs(v, u, show);
        else if (v != parent)
            cycle = true;
    }
}

int main() {
    int E;
    cout << "Enter number of vertices (N): ";
    cin >> N;
    cout << "Enter number of edges (E): ";
    cin >> E;

    adj.resize(N);

    // Read the edges (undirected, so add each edge in both directions)
    cout << "Enter " << E << " edges (u v), vertices are 0 to " << N - 1 << ":\n";
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        if (u < 0 || u >= N || v < 0 || v >= N) {
            cout << "Invalid edge, enter it again.\n";
            i--;
            continue;
        }
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Sort neighbours so the traversal order is predictable (smallest first)
    for (int u = 0; u < N; u++) sort(adj[u].begin(), adj[u].end());

    printGraph();

    int start;
    cout << "\nEnter starting vertex: ";
    cin >> start;
    if (start < 0 || start >= N) {
        cout << "Invalid starting vertex.\n";
        return 0;
    }

    cout << "\nBFS order: ";
    bfs(start);

    visited.assign(N, false);
    cout << "\nDFS order: ";
    dfs(start, -1, true);
    cout << "\n";

    // Cycle detection: run DFS from every unvisited vertex,
    // so cycles in other connected parts of the graph are also found
    visited.assign(N, false);
    cycle = false;
    for (int u = 0; u < N; u++)
        if (!visited[u]) dfs(u, -1, false);

    if (cycle) cout << "\nCycle Detected in Graph\n";
    else       cout << "\nNo Cycle Found in Graph\n";

    return 0;
}