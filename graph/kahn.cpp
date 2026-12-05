#include <bits/stdc++.h>
using namespace std;

int main() {
    ifstream fin("input.txt");

    int n, m;
    fin >> n >> m;

    vector<vector<int>> graph(n);
    vector<int> indegree(n, 0);

    for (int i = 0; i < m; i++) {
        int u, v;
        fin >> u >> v;
        --u;
        --v;
        graph[u].push_back(v);
        indegree[v]++;
    }

    queue<int> q;

    // Nodes with no prerequisites are ready
    for (int i = 0; i < n; i++) {
        if (indegree[i] == 0)
            q.push(i);
    }

    vector<int> topo;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        topo.push_back(u);

        for (int v : graph[u]) {
            indegree[v]--;
            if (indegree[v] == 0)
                q.push(v);
        }
    }

    if (topo.size() != n) {
        cout << "Cycle detected\\n";
    } else {
        cout << "Topological order: ";
        for (int x : topo)
            cout << x + 1 << " ";
        cout << "\\n";
    }

    return 0;
}