#include<iostream>
#include<vector>
#include<queue>
#include<functional>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; cin >> n >> m;
    vector<vector<int>> graph(n + 1);
    vector<int> in_degree(n + 1, 0);

    for (int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        graph[u].push_back(v);
        in_degree[v]++;
    }

    vector<int> topo_order;

    // 使用小根堆，优先取出编号最小的顶点
    priority_queue<int, vector<int>, greater<int>> q;

    for (int u = 1; u <= n; u++)
        if (in_degree[u] == 0) q.push(u);

    while (!q.empty()) {
        int u = q.top(); q.pop();
        topo_order.push_back(u);

        for (int v : graph[u])
            if (--in_degree[v] == 0) q.push(v);
    }

    for (int i = 0; i < topo_order.size(); i++) {
        cout << 'v' << topo_order[i];
        if (i < topo_order.size() - 1) cout << " ";
    }
}