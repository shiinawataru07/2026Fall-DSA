#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m; cin >> n >> m;
    vector<vector<pair<int, long long>>> adj(n + 1);
    vector<int> topo;
    vector<int> indeg(n + 1, 0);
    while (m--) {
        int u, v; long long w; cin >> u >> v >> w;
        adj[u].push_back({v, w});
        indeg[v]++;
    }
    queue<int> q;
    for (int i = 1; i <= n; i++) if (!indeg[i]) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        topo.push_back(u);
        for (auto [v, w] : adj[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }
    vector<long long> ve(n + 1, 0);
    for (int u : topo) {
        for (auto [v, w] : adj[u]) {
            ve[v] = max(ve[v], ve[u] + w);
        }
    }
    long long T = 0;
    for (int i = 1; i <= n; i++) {
        T = max(T, ve[i]);
    }
    cout << T << '\n';
    vector<long long> vl(n + 1, T);
    for (int i = (int)topo.size() - 1; i >= 0; i--) {
        int u = topo[i];
        for (auto [v, w] : adj[u]) {
            vl[u] = min(vl[u], vl[v] - w);
        }
    }
    vector<pair<int, int>> ans;
    for (int u = 1; u <= n; u++) {
        for (auto [v, w] : adj[u]) {
            if (ve[u] == vl[v] - w) {
                ans.push_back({u, v});
            }
        }
    }
    sort(ans.begin(), ans.end());
    for (auto [u, v] : ans) cout << u << ' ' << v << '\n';
}