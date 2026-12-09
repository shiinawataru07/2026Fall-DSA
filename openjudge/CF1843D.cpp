#include<iostream>
#include<vector>
using namespace std;
int dp[200001];
void dfs(int u, int p, vector<vector<int>>& adj) {
    dp[u] = 0;
    for (int v : adj[u]) {
        if (v == p) continue;
        dfs(v, u, adj);
        dp[u] += dp[v];
    }
    if (dp[u] == 0) dp[u] = 1;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<vector<int>> adj(n + 1, vector<int>());
        for (int i = 0; i < n - 1; i++) {
            int u, v; cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        dfs(1, 0, adj);
        int q; cin >> q;
        while (q--) {
            int x, y; cin >> x >> y;
            cout << 1LL * dp[x] * dp[y] << "\n";
        }
    }
}