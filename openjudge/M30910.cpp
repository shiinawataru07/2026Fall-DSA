#include<iostream>
#include<vector>
#include<queue>
#include<functional>
#include<climits>
using namespace std;

long long dijkstra(int n, vector<vector<pair<int, int>>>& adj) {
    vector<int> dist(n + 1, INT_MAX);
    dist[1] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (dist[v] > d + w) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }
    long long ans = 0;
    for (int i = 1; i <= n; i++) ans += dist[i];
    return ans;
}

int main () {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m; cin >> n >> m;
    vector<vector<pair<int, int>>> adj(n + 1);
    vector<vector<pair<int, int>>> radj(n + 1);
    while (m--) {
        int u, v, w; cin >> u >> v >> w;
        adj[u].push_back({v, w});
        radj[v].push_back({u, w});
    }
    cout << dijkstra(n, adj) + dijkstra(n, radj);
}