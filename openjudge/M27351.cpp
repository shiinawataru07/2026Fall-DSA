#include<iostream>
#include<vector>
#include<queue>
#include<unordered_set>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m; cin >> n >> m;
    vector<unordered_set<int>> adj(n + 1);
    while (m--) {
        int u, v; cin >> u >> v;
        adj[u].insert(v);
        adj[v].insert(u);
    }
    unordered_set<int> visited;
    for (int i = 1; i <= n; ++i) visited.insert(i);
    int scccnt = 0;
    while (!visited.empty()) {
        int u = *visited.begin();
        visited.erase(u);
        ++scccnt;
        queue<int> q;
        q.push(u);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (auto it = visited.begin(); it != visited.end();) {
                int w = *it;
                if (!adj[v].count(w)) {
                    q.push(w);
                    it = visited.erase(it);
                } else ++it;
            }
        }
    }
    cout << scccnt - 1;
}