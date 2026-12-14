#include<iostream>
#include<queue>
#include<vector>
#include<string>
#include<map>
using namespace std;
bool similar(const string& a, const string& b) {
    int diff = 0;
    for (int i = 0; i < 4; ++i) if (a[i] != b[i]) ++diff;
    return diff <= 1;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    vector<string> dist(n);
    map<string, int> mp;
    vector<vector<int>> graph(n);
    for (int i = 0; i < n; ++i) {
        cin >> dist[i];
        mp[dist[i]] = i;
        for (int j = 0; j < i; ++j) {
            if (similar(dist[i], dist[j])) {
                graph[i].push_back(j);
                graph[j].push_back(i);
            }
        }
    }
    string src, dst; cin >> src >> dst;
    queue<vector<int>> q;
    vector<bool> visited(n, false);
    q.push({mp[src]});
    visited[mp[src]] = true;
    while (!q.empty()) {
        auto path = q.front(); q.pop();
        int u = path.back();
        if (u == mp[dst]) {
            for (int i = 0; i < path.size(); ++i) {
                cout << dist[path[i]];
                if (i != path.size() - 1) cout << " ";
            }
            return 0;
        }
        for (int v : graph[u]) {
            if (!visited[v]) {
                visited[v] = true;
                auto new_path = path;
                new_path.push_back(v);
                q.push(new_path);
            }
        }
    }
    cout << "NO";
}