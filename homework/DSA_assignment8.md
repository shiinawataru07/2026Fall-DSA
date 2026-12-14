# DSA Assignment #8: 编程练习

*Updated: 2026-10-21 19:30 (GMT+8)*  
*完成学生：<mark>张然博、信息科学技术学院</mark>*



>**说明：**
>
>内容要求：每个题目包含：**解题思路**（可选）、**源代码**、**Accepted 截图**、**预估耗时**（可选）。
>



## 1. 题目

### M28046: 词梯

bfs, http://cs101.openjudge.cn/practice/28046/


思路：

将每个单词视为图中的一个顶点，枚举所有单词对，若两个单词恰好有一个字母不同，则建立一条无向边。利用 BFS 从起始单词开始搜索，队列中存储当前路径，并用 visited 数组避免重复访问。由于 BFS 按层搜索，第一次到达目标单词时得到的路径即为最短路径。若搜索结束仍未到达目标单词，则输出 NO。


预估耗时：



代码

```cpp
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
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>


![img](imgs/M28046.png)


### M433.最小基因变化

bfs, https://leetcode.cn/problems/minimum-genetic-mutation/


思路：

将每个基因视为图中的顶点，若两个基因恰好有一个字符不同，则建立无向边。若起始基因不在基因库中，则将其加入。利用 BFS 从起始基因开始搜索，用 dist 数组同时记录访问状态和最短距离，第一次到达目标基因时返回最短距离，若无法到达则返回 -1。

预估耗时：



代码

```cpp
class Solution {
public:
    bool similar(const string& a, const string& b) {
        int diff = 0;
        for (int i = 0; i < 8; ++i) if (a[i] != b[i]) ++diff;
        return diff <= 1;
    }
    int minMutation(string startGene, string endGene, vector<string>& bank) {
        if (startGene == endGene) return 0;
        map<string, int> mp;
        int n = bank.size();
        for (int i = 0; i < n; i++) mp[bank[i]] = i;
        if (!mp.count(endGene)) return -1;
        if (!mp.count(startGene)) {
            mp[startGene] = n++;
            bank.push_back(startGene);
        }
        vector<vector<int>> graph(n);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (similar(bank[i], bank[j])) {
                    graph[i].push_back(j);
                    graph[j].push_back(i);
                }
            }
        }
        queue<int> q;
        vector<int> dist(n, -1);
        int src = mp[startGene], dst = mp[endGene];
        q.push(src);
        dist[src] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (u == dst) return dist[u];
            for (int v : graph[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
        }
        return -1;
    }
};
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M433.png)



### sy382: 有向图判环 中等

Karn, dfs, Floyd-Warshall, https://sunnywhy.com/sfbj/10/3/382


思路：

使用 Kahn 算法进行判环。如果发现整张图的拓扑排序长度小于顶点数，则说明图中存在环。

预估耗时：



代码

```cpp
#include<iostream>
#include<vector>
#include<queue>
using namespace std;

int main() {
    int n; int m; cin >> n >> m;
    vector<vector<int>> graph(n);
    vector<int> indeg(n);
    queue<int> q;
    int topo = 0;
    while (m--) {
        int u, v; cin >> u >> v;
        graph[u].push_back(v);
        ++indeg[v];
    }
    for (int i = 0; i < n; ++i) if (indeg[i] == 0) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        ++topo;
        for (int v : graph[u]) if (--indeg[v] == 0) q.push(v);
    }
    cout << (topo == n ? "No" : "Yes");
}
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/sy382.png)



### M909.蛇梯棋

bfs, https://leetcode.cn/problems/snakes-and-ladders/


思路：

BFS（广度优先搜索）

将棋盘的每个格子视为图中的节点，从编号 1 开始进行 BFS。每次枚举掷骰子能够到达的 1~6 个位置，通过蛇形编号计算对应的二维坐标。如果遇到蛇或梯子，则直接跳转到目标位置。

使用 visited 数组避免重复访问，BFS 每遍历一层代表掷一次骰子。第一次到达 n² 时的层数就是最少掷骰子次数。如果无法到达，则返回 -1。

预估耗时：



代码

```cpp
class Solution {
public:
    int snakesAndLadders(vector<vector<int>>& board) {
        int n = board.size();
        vector<bool> visited(n * n + 1, false);
        queue<int> q;
        q.push(1);
        visited[1] = true;
        int step = 0;
        while (!q.empty()) {
            int sz = q.size();
            while (sz--) {
                int cur = q.front(); q.pop();
                if (cur == n * n) return step;
                for (int i = cur + 1; i <= min(cur + 6, n * n); i++) {
                    int r = (i - 1) / n;
                    int c = (i - 1) % n;
                    if (r % 2 == 1) c = n - 1 - c;
                    r = n - 1 - r;
                    int next = board[r][c] == -1 ? i : board[r][c];
                    if (visited[next]) continue;
                    visited[next] = true;
                    q.push(next);
                }
            }
            step++;
        }
        return -1;
    }
};
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M909.png)



### M28050: 骑士周游

dfs, http://cs101.openjudge.cn/practice/28050/


思路：

采用 DFS + 回溯算法，使用 visited 数组记录已经访问的格子，当走过 n²-1 步时，说明周游成功。为避免超时，先利用棋盘大小和起点坐标的奇偶性排除无解情况，再使用 Warnsdorff 启发式搜索，优先访问后续可走位置最少的格子，并对无法继续访问的孤立格子进行剪枝，从而减少无效搜索和回溯，提高搜索效率。

预估耗时：



代码

```cpp
#include<iostream>
#include<vector>
#include<algorithm>
#include<tuple>
using namespace std;

int n;
int sx, sy;
bool visited[20][20];
int dx[8] = {1, 2, 2, 1, -1, -2, -2, -1};
int dy[8] = {2, 1, -1, -2, -2, -1, 1, 2};
bool valid(int x, int y) { return x >= 0 && x < n && y >= 0 && y < n; }
int degree(int x, int y) {
    int cnt = 0;
    for (int dir = 0; dir < 8; dir++) {
        int nx = x + dx[dir];
        int ny = y + dy[dir];
        if (valid(nx, ny) && !visited[nx][ny])
            cnt++;
    }
    return cnt;
}
bool dfs(int x, int y, int step) {
    if (step == n * n - 1) return true;
    vector<tuple<int, int, int>> candidates;
    for (int dir = 0; dir < 8; dir++) {
        int nx = x + dx[dir];
        int ny = y + dy[dir];
        if (valid(nx, ny) && !visited[nx][ny]) {
            int cnt = degree(nx, ny);
            if (cnt == 0 && step != n * n - 2) return false;
            int a = 2 * nx - n + 1;
            int b = 2 * ny - n + 1;
            int dist = a * a + b * b;
            candidates.push_back({cnt, -dist, dir});
        }
    }
    sort(candidates.begin(), candidates.end());
    for (auto p : candidates) {
        int dir = get<2>(p);
        int nx = x + dx[dir];
        int ny = y + dy[dir];
        visited[nx][ny] = true;
        if (dfs(nx, ny, step + 1)) return true;
        visited[nx][ny] = false;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> sx >> sy;
    if (n < 5 || (n % 2 == 1 && (sx + sy) % 2 == 1)) {
        cout << "fail";
        return 0;
    }
    visited[sx][sy] = true;
    if (dfs(sx, sy, 0)) cout << "success";
    else cout << "fail";
}
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M28050.png)



### T37.解数独

backtracking, hash table, https://leetcode.cn/problems/sudoku-solver/


思路：

采用 DFS + 回溯算法，使用集合分别记录每行、每列和每个九宫格中已出现的数字，快速判断数字是否合法。利用最小堆优先选择候选数字较少的空格进行搜索，减少搜索分支。若填入数字后无法得到合法解，则撤销操作并回溯，直到所有空格填满。

预估耗时：



代码

```python
class Solution:
    def solveSudoku(self, board: list[list[str]]) -> None:
        """
        Do not return anything, modify board in-place instead.
        """
        rows = [set() for _ in range(9)]
        cols = [set() for _ in range(9)]
        boxs = [[set() for _ in range(3)] for _ in range(3)]
        empty_pos = []
        for i, row in enumerate(board):
            for j, b in enumerate(row):
                if b == '.': empty_pos.append((i, j))
                else:
                    x = int(b)
                    rows[i].add(x)
                    cols[j].add(x)
                    boxs[i // 3][j // 3].add(x)
        get_candidates = lambda i, j: 9 - len(rows[i] | cols[j] | boxs[i // 3][j // 3])
        empty_heap = [(get_candidates(i, j), i, j) for i, j in empty_pos]
        heapify(empty_heap)
        def dfs() -> bool:
            if not empty_heap: return True
            _, i, j = heappop(empty_heap)
            candidates = 0
            for x in range(1, 10):
                if x in rows[i] or x in cols[j] or x in boxs[i // 3][j // 3]: continue
                board[i][j] = digits[x]
                rows[i].add(x)
                cols[j].add(x)
                boxs[i // 3][j // 3].add(x)
                if dfs(): return True
                rows[i].remove(x)
                cols[j].remove(x)
                boxs[i // 3][j // 3].remove(x)
                candidates += 1
            heappush(empty_heap, (candidates, i, j))
            return False
        dfs()
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/T37.png)



## 2. 学习总结和收获

<mark>如果作业题目简单，有否额外练习题目，比如：OJ“数算2026fall每日选做”、CF、LeetCode、洛谷等网站题目。</mark>

