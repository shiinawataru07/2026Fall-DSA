#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    while (cin >> n) {
        vector<vector<int>> g(n, vector<int>(n));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                cin >> g[i][j];
        vector<int> dist = g[0];
        vector<bool> visited(n, false);
        visited[0] = true;
        int ans = 0;
        for (int i = 0; i < n - 1; i++) {
            int min_dist = 1e9, min_index = -1;
            for (int u = 0; u < n; u++) {
                if (!visited[u] && dist[u] < min_dist) {
                    min_dist = dist[u];
                    min_index = u;
                }
            }
            visited[min_index] = true;
            ans += dist[min_index];
            for (int v = 0; v < n; v++) {
                if (!visited[v]) {
                    dist[v] = min(dist[v], g[min_index][v]);
                }
            }
        }
        cout << ans << "\n";
    }
}