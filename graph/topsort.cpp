#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> graph;
vector<int> color, topo;
bool hasCycle = false;

void dfs(int u) {
    color[u] = 1; // gray

    for (int v : graph[u]) {
        if (color[v] == 0) {
            dfs(v);
        } else if (color[v] == 1) {
            hasCycle = true; // back edge
        }
    }

    color[u] = 2; // black
    topo.push_back(u);
}

int main() {
    int n, m;
    cin >> n >> m;

    graph.assign(n, {});
    color.assign(n, 0);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;
        graph[u].push_back(v);
    }

    for (int i = 0; i < n; i++) {
        if (color[i] == 0)
            dfs(i);
    }

    if (hasCycle) {
        cout << "Cycle detected\\n";
        return 0;
    }

    reverse(topo.begin(), topo.end());

    cout << "Topological order: ";
    for (int x : topo)
        cout << x + 1 << " ";
    cout << "\\n";

    return 0;
}