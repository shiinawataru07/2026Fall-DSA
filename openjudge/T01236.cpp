#include<iostream>
#include<vector>
#include<stack>
#include<algorithm>
using namespace std;

void dfs1(vector<vector<int>>& adj, vector<bool>& visited, stack<int>& stk, int u) {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) dfs1(adj, visited, stk, v);
    }
    stk.push(u);
}

void dfs2(vector<vector<int>>& radj, vector<bool>& visited, vector<int>& component, int u) {
    visited[u] = true;
    component.push_back(u);
    for (int v : radj[u]) {
        if (!visited[v]) dfs2(radj, visited, component, v);
    }
}

int main() {
    int n; cin >> n;
    vector<vector<int>> adj(n + 1);
    vector<vector<int>> radj(n + 1);
    vector<bool> visited(n + 1, false);
    stack<int> stk;
    for (int i = 1; i <= n; i++) {
        int x;
        while (cin >> x && x != 0) {
            adj[i].push_back(x);
            radj[x].push_back(i);
        }
    }
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) dfs1(adj, visited, stk, i);
    }
    visited.assign(n + 1, false);
    vector<vector<int>> sccs;
    while (!stk.empty()) {
        int u = stk.top(); stk.pop();
        if (!visited[u]) {
            vector<int> component;
            dfs2(radj, visited, component, u);
            sccs.push_back(component);
        }
    }
    int m = sccs.size();
    vector<int> belongs(n + 1);
    for (int i = 0; i < m; i++) {
        for (int u : sccs[i]) belongs[u] = i;
    }
    vector<int> indeg(m, 0), outdeg(m, 0);
    for (int u = 1; u <= n; u++) {
        for (int v : adj[u]) {
            if (belongs[u] != belongs[v]) {
                outdeg[belongs[u]]++;
                indeg[belongs[v]]++;
            }
        }
    }
    int p = 0, q = 0;
    for (int i = 0; i < m; i++) {
        if (indeg[i] == 0) p++;
        if (outdeg[i] == 0) q++;
    }
    cout << p << endl;
    cout << (m == 1 ? 0 : max(p, q)) << endl;
}