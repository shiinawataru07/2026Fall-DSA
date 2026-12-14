# DSA Assignment #9: 编程练习

*Updated: 2026-11-06 15:07 (GMT+8)*  
*完成学生：<mark>张然博，信息科学技术学院</mark>*



>**说明：**
>
>内容要求：每个题目包含：**解题思路**（可选）、**源代码**、**Accepted 截图**、**预估耗时**（可选）。
>



## 1. 题目

### M20741: 两座孤岛最短距离

bfs, http://cs101.openjudge.cn/practice/20741/


思路：

采用两次 BFS（广度优先搜索）。
1. 第一次 BFS：从任意一个陆地格子出发，遍历第一座岛屿，标记所有陆地，并将与海洋相邻的边界格子加入队列 q2。
2. 第二次 BFS：从 q2 中的所有边界格子同时出发，向海洋逐层扩展，每扩展一层，距离 k 加一。
3. 当首次遇到未访问的陆地时，说明到达第二座岛屿，此时 k 就是连接两座岛屿需要填充的最少海洋格子数。

预估耗时：



代码

```cpp
#include<iostream>
#include<vector>
#include<string>
#include<queue>
using namespace std;

int n;
bool valid(int x, int y) { return x >= 0 && x < n && y >= 0 && y < n; }
int dx[4] = {0, 0, 1, -1};
int dy[4] = {1, -1, 0, 0};

int main() {
    cin >> n;
    vector<vector<int>> island(n, vector<int>(n));
    vector<vector<bool>> visited(n, vector<bool>(n, false));
    int sx, sy;
    for (int i = 0; i < n; ++i) {
        string str; cin >> str;
        for (int j = 0; j < n; ++j) {
            island[i][j] = str[j] - '0';
            if (island[i][j] == 1) {
                sx = i; sy = j;
            }
        }
    }
    int k = 0;
    queue<pair<int, int>> q;
    queue<pair<int, int>> q2;
    q.push({sx, sy});
    visited[sx][sy] = true;
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        for (int dir = 0; dir < 4; ++dir) {
            int nx = x + dx[dir], ny = y + dy[dir];
            if (valid(nx, ny) && island[nx][ny] == 0) {
                q2.push({x, y});
                break;
            }
        }
        for (int dir = 0; dir < 4; ++dir) {
            int nx = x + dx[dir], ny = y + dy[dir];
            if (valid(nx, ny) && !visited[nx][ny] && island[nx][ny] == 1) {
                visited[nx][ny] = true;
                q.push({nx, ny});
            }
        }
    }
    while (!q2.empty()) {
        int sz = q2.size();
        while (sz--) {
            auto [x, y] = q2.front(); q2.pop();
            for (int dir = 0; dir < 4; ++dir) {
                int nx = x + dx[dir], ny = y + dy[dir];
                if (valid(nx, ny) && !visited[nx][ny]) {
                    if (island[nx][ny] == 1) {
                        cout << k << endl;
                        return 0;
                    }
                    visited[nx][ny] = true;
                    q2.push({nx, ny});
                }
            }
        }
        k++;
    }
}
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M20741.png)



### M24637: 宝藏二叉树

dp, dfs http://cs101.openjudge.cn/practice/24637/


思路：

采用树形动态规划（DP），自底向上进行状态转移。
1. 定义 dp[i] 为以节点 i 为根的子树能够获得的最大权值和。
2. 对于节点 i，有两种选择：
   - 选择当前节点：获得 v[i]，跳过其子节点，加上所有孙节点的 dp 值。
   - 不选择当前节点：直接累加其所有子节点的 dp 值。
3. 取两种方案的最大值作为 dp[i]，按照节点编号从大到小计算，最终输出 dp[1]。

预估耗时：



代码

```cpp
#include<iostream>
#include<vector>
using namespace std;
int main() {
    int n; cin >> n;
    vector<int> v(n + 1);
    for (int i = 1; i <= n; ++i) cin >> v[i];
    vector<int> dp(n + 1);
    for (int i = n; i >= 1; --i) {
        int c1 = v[i];
        for (int j = i * 4; j <= min(n, i * 4 + 3); ++j) c1 += dp[j];
        int c2 = 0;
        for (int j = i * 2; j <= min(n, i * 2 + 1); ++j) c2 += dp[j];
        dp[i] = max(c1, c2);
    }
    cout << dp[1] << endl;
}
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M24637.png)



### M30720: 败方树的构建与维护

http://cs101.openjudge.cn/practice/30720/


思路：

使用两个数组 W 和 L 分别记录每个结点的胜者和败者。初始化时，将原数组作为叶子结点，自底向上进行比较，较小值存入 W，较大值存入 L，最终将全局最小值存入 L[0]。

每次修改时，更新对应叶子结点的值，沿父结点逐层向上重新计算胜者和败者，最后更新冠军结点并输出 L 数组的前 n 个元素。


预估耗时：



代码

```cpp
#include<iostream>
#include<vector>
using namespace std;
int main() {
    int n, m; cin >> n >> m;
    vector<int> L(2 * n);
    vector<int> W(2 * n);
    for (int i = n; i < 2 * n; i++) {
        cin >> L[i];
        W[i] = L[i];
    }
    for (int i = n - 1; i > 0; i--) {
        W[i] = min(W[i * 2], W[i * 2 + 1]);
        L[i] = max(W[i * 2], W[i * 2 + 1]);
    }
    L[0] = W[1];
    for (int i = 0; i < n; i++) cout << L[i] << (i == n - 1 ? '\n' : ' ');
    while (m--) {
        int idx, val; cin >> idx >> val;
        idx += n;
        W[idx] = val;
        while (idx > 1) {
            idx /= 2;
            W[idx] = min(W[idx * 2], W[idx * 2 + 1]);
            L[idx] = max(W[idx * 2], W[idx * 2 + 1]);
        }
        L[0] = W[1];
        for (int i = 0; i < n; i++) cout << L[i] << (i == n - 1 ? '\n' : ' ');
    }
}
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M30720.png)



### M02186: Popular Cows

SCC, http://cs101.openjudge.cn/practice/02186/


思路：

采用 Kosaraju 算法 + 缩点。
1. 建立原图和反图，对原图进行第一次 DFS，记录每个节点的搜索完成顺序。
2. 按照完成顺序的逆序对反图进行 DFS，求出所有强连通分量。
3. 将每个强连通分量看作一个点，统计缩点后各点的出度和包含的原节点数量。
4. 如果只有一个出度为 0 的强连通分量，那么其他所有节点都能到达该分量，输出该分量的节点数；否则输出 0。
代码使用栈模拟 DFS，避免递归层数过深导致栈溢出。

预估耗时：



代码

```cpp
#include <iostream>
#include <stack>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    vector<vector<int>> radj(n + 1);
    while (m--) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        radj[v].push_back(u);
    }
    vector<bool> visited(n + 1, false);
    stack<int> stk;
    stack<int> dfsstk;
    vector<int> idx(n + 1, 0);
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
    while (!stk.empty()) {
        int u = stk.top();
        stk.pop();
        if (!visited[u]) {
            dfsstk.push(u);
            visited[u] = true;
            while (!dfsstk.empty()) {
                int v = dfsstk.top();
                dfsstk.pop();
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
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M02186.png)



### T02337: Catenyms

Eulerian Path, http://cs101.openjudge.cn/practice/02337/


思路：

将 26 个英文字母视为顶点，每个单词视为一条从首字母指向尾字母的有向边。由于每个单词必须恰好使用一次，问题转化为求字典序最小的有向图欧拉路径。
1. 确定起点：统计每个顶点的入度与出度。若存在欧拉回路，则从字典序最小的单词的首字母出发；否则，从出度比入度大 1 的顶点出发。若不满足欧拉路径的度数条件，则无解。
2. 邻接表排序：将每个顶点的出边按单词字典序降序排列，方便通过 pop_back() 取出最小的边。
3. Hierholzer 算法：DFS 时不断取出并删除字典序最小的出边，在递归返回时将该单词加入答案，而不是在递归进入时加入，从而避免提前走入死路。
4. 检查并输出：若答案中的单词数量不足 \(n\)，则无解；否则反转答案并输出。

预估耗时：



代码

```cpp
#include<iostream>
#include<vector>
#include<string>
#include<algorithm>
using namespace std;

void dfs(int u, vector<vector<string>>& arr, vector<string>& ans) {
    while (!arr[u].empty()) {
        string s = arr[u].back();
        arr[u].pop_back();
        dfs(s.back() - 'a', arr, ans);
        ans.push_back(s);
    }
}

int main() {
    int casenum; cin >> casenum;
    while (casenum--) {
        int n; cin >> n;
        string start(21, 'z');
        vector<vector<string>> arr(26);
        vector<int> indeg(26, 0);
        for (int i = 0; i < n; i++) {
            string s; cin >> s;
            if (s < start) start = s;
            arr[s.front() - 'a'].push_back(s);
            indeg[s.back() - 'a']++;
            indeg[s.front() - 'a']--;
        }
        int pos = 0, neg = 0;
        int st = start.front() - 'a';
        bool valid = true;
        for (int i = 0; i < 26; i++) {
            if (indeg[i] == 1) pos++;
            else if (indeg[i] == -1) {
                neg++;
                st = i;
            }
            else if (indeg[i] != 0) valid = false;
        }
        if (!((pos == 1 && neg == 1) || (pos == 0 && neg == 0))) valid = false;
        if (!valid) {
            cout << "***" << endl;
            continue;
        }
        for (auto &v : arr) sort(v.rbegin(), v.rend());
        vector<string> ans;
        dfs(st, arr, ans);
        if (ans.size() != n) {
            cout << "***" << endl;
            continue;
        }
        reverse(ans.begin(), ans.end());
        for (int i = 0; i < ans.size(); i++) {
            if (i) cout << ".";
            cout << ans[i];
        }
        cout << endl;
    }
}
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/T02337.png)



### T01236: Network of Schools 238

SCC, http://cs101.openjudge.cn/practice/01236/


思路：

使用 Kosaraju 算法求出原图的所有强连通分量，将每个强连通分量缩为一个顶点，得到一个有向无环图（DAG）。遍历原图的所有边，统计缩点后各顶点的入度和出度。
- 子任务 A：入度为 0 的顶点无法从其他顶点获得软件，因此答案为入度为 0 的顶点数量 \(p\)。
- 子任务 B：要使整个图强连通，需要为所有入度为 0 的顶点添加入边，为所有出度为 0 的顶点添加出边。设出度为 0 的顶点数量为 \(q\)，则最少需要添加 \(\max(p,q)\) 条边。
特别地，若原图只有一个强连通分量，则直接输出 \(1\) 和 \(0\)。

预估耗时：



代码

```cpp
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
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>


![img](imgs/T01236.png)


## 2. 学习总结和收获

<mark>如果作业题目简单，有否额外练习题目，比如：OJ“数算2026fall每日选做”、CF、LeetCode、洛谷等网站题目。</mark>

