#include <bits/stdc++.h>
using namespace std;

int main() {
    const int INF = 1e9;

    int n, m;
    cin >> n >> m;

    vector<vector<array<int,2>>> adj(n);

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        u--;
        v--;

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});   // undirected graph
    }

    int start = 0;   // node 1 in the input

    vector<int> dist(n, INF);

    priority_queue<
        array<int,2>,
        vector<array<int,2>>,
        greater<array<int,2>>
    > pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        auto cur = pq.top();
        pq.pop();

        int d = cur[0];
        int u = cur[1];

        // Skip outdated entries
        if (d > dist[u]) continue;

        for (auto edge : adj[u]) {
            int v = edge[0];
            int w = edge[1];

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    cout << "Shortest distances from node 1:\\n";
    for (int i = 0; i < n; i++) {
        cout << "Node " << i + 1 << ": " << dist[i] << "\\n";
    }

    return 0;
}