#include <iostream>
#include <stack>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; int m; cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    vector<vector<int>> radj(n + 1);

    while (m--) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        radj[v].push_back(u);
    }

    vector<bool> visited(n + 1, false);
    stack<int> stk;
    stack<int> dfsstk;
    vector<int> idx(n + 1, 0);

    // 第一次 DFS：记录节点的完成顺序
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            dfsstk.push(i);
            visited[i] = true;

            while (!dfsstk.empty()) {
                int u = dfsstk.top();

                if (idx[u] < adj[u].size()) {
                    int v = adj[u][idx[u]++];

                    if (!visited[v]) {
                        visited[v] = true;
                        dfsstk.push(v);
                    }
                } else {
                    dfsstk.pop();
                    stk.push(u);
                }
            }
        }
    }

    fill(visited.begin(), visited.end(), false);
    vector<int> scc(n + 1, -1);
    int cnt = 0;

    // 第二次 DFS：划分强连通分量
    while (!stk.empty()) {
        int u = stk.top(); stk.pop();

        if (!visited[u]) {
            dfsstk.push(u);
            visited[u] = true;

            while (!dfsstk.empty()) {
                int v = dfsstk.top(); dfsstk.pop();
                scc[v] = cnt;

                for (int w : radj[v]) {
                    if (!visited[w]) {
                        visited[w] = true;
                        dfsstk.push(w);
                    }
                }
            }
            cnt++;
        }
    }

    // 缩点，统计各强连通分量的出度和节点数
    vector<int> outdeg(cnt, 0);
    vector<int> num(cnt, 0);

    for (int u = 1; u <= n; u++) {
        num[scc[u]]++;

        for (int v : adj[u]) {
            if (scc[u] != scc[v]) {
                outdeg[scc[u]]++;
            }
        }
    }

    // 寻找唯一的出度为 0 的强连通分量
    int ans = -1;

    for (int i = 0; i < cnt; i++) {
        if (outdeg[i] == 0) {
            if (ans == -1) {
                ans = i;
            } else {
                cout << 0 << endl;
                return 0;
            }
        }
    }

    cout << num[ans] << endl;
    return 0;
}