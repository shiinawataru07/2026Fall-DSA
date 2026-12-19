# DSA Assignment #B: 编程练习

*Updated: 2026-11-27 21:49 (GMT+8)*  
*完成学生：<mark>张然博、信息科学技术学院</mark>*



>**说明：**
>
>内容要求：每个题目包含：**解题思路**（可选）、**源代码**、**Accepted 截图**、**预估耗时**（可选）。
>



## 1. 题目

### M27351:01最小生成树

补图的连通分量, http://cs101.openjudge.cn/practice/27351


思路：

根据 Kruskal 算法，先考虑所有 0 权边构成的图，若其有 \(k\) 个连通分量，则最小生成树的边权和为 \(k-1\)。

由于 0 权边数量过多，不能显式建图，因此用哈希集合存储 1 权边，并维护一个未访问节点集合。BFS 时只遍历未访问节点，若两点之间不存在 1 权边，则将该节点入队并从集合中删除。

每次枚举要么删除一个未访问节点，要么对应一条 1 权边，因此累计枚举次数不超过 \(n+m\)。

预估耗时：



代码

```cpp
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
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M27351.png)



### M30910:邮递员送快递

正向/反向图 Dijkstra, http://cs101.openjudge.cn/practice/30910


思路：

由于每送完一件快递都要返回邮局，因此答案为村庄 1 到所有村庄的最短距离之和，加上所有村庄到村庄 1 的最短距离之和。
- 去程： 在原图中以 1 为起点做一次 Dijkstra。
- 回程： 将所有有向边反向，在反图中以 1 为起点再做一次 Dijkstra。因为原图中 \(i\to1\) 的最短距离等于反图中 \(1\to i\) 的最短距离。
将两次 Dijkstra 得到的所有最短距离累加，即为答案。

预估耗时：



代码

```cpp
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
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M30910.png)



### M30899:火星大工程

关键路径, http://cs101.openjudge.cn/practice/30899


思路：

采用拓扑排序 + 关键路径算法，将科考站视为顶点，维修保养任务视为带权有向边。
1. 对图进行拓扑排序，得到顶点的拓扑序列。
2. 按拓扑序正向遍历，计算每个顶点的最早建成时间：ve[v] = max(ve[v], ve[u] + w)，其中 ve 的最大值 T 即为最短总工期。
3. 将所有顶点的最晚建成时间 vl 初始化为 T，按逆拓扑序遍历，更新 vl[u] = min(vl[u], vl[v] - w)。
4. 遍历所有边，若 ve[u] == vl[v] - w，说明该任务的最早和最晚开始时间相等，为关键活动。
5. 将所有关键活动存入数组，按字典序排序后输出。

预估耗时：



代码

```cpp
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
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M30899.png)



### T30868:upstairs

同余最短路, http://cs101.openjudge.cn/practice/30868


思路：

采用同余最短路算法。选取 \(a,b,c\) 中最小的正整数 \(a\) 作为模数，将楼层按照模 \(a\) 的余数划分为 \(a\) 个结点。对于每个结点 \(u\)，向 \((u+b)\bmod a\) 和 \((u+c)\bmod a\) 分别建立权值为 \(b,c\) 的有向边。从结点 0 出发运行 Dijkstra，求出每个余数对应的最小可达楼层。

对于每次询问 \(h\)，若 \(h\geq dist[h\bmod a]\)，则可以通过若干次增加 \(a\) 到达目标楼层，否则不可达。特判三个数均为 0 的情况。

预估耗时：



代码

```cpp
#include<iostream>
#include<queue>
#include<vector>
#include<algorithm>
#include<functional>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int a, b, c, q; cin >> a >> b >> c >> q;
    if (a == 0 && b == 0 && c == 0) {
        while (q--) {
            long long x; cin >> x;
            cout << (x == 0 ? "Yes" : "No") << "\n";
        }
        return 0;
    }
    if (b > 0 && b > a) swap(a, b);
    if (c > 0 && c > a) swap(a, c);
    vector<long long> dist(a, 4e18);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    dist[0] = 0;
    pq.push({0, 0});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;
        int w = b, v = (u + w) % a;
        if (dist[v] > d + w) {
            dist[v] = d + w;
            pq.push({dist[v], v});
        }
        w = c, v = (u + w) % a;
        if (dist[v] > d + w) {
            dist[v] = d + w;
            pq.push({dist[v], v});
        }
    }
    while (q--) {
        long long x; cin >> x;
        cout << (dist[x % a] <= x ? "Yes" : "No") << "\n";
    }
}
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/T30868.png)



### M08210:河中跳房子

binary search, greedy, http://cs101.openjudge.cn/pctbook/M08210/


思路：

采用二分答案 + 贪心的方法。二分枚举最短跳跃距离 mid，从起点开始依次遍历石头，若当前石头与上一块保留的石头距离小于 mid，则移除当前石头，否则保留。
若终点距离不足，则计为移除最后一块保留的石头。
统计需要移除的石头数量，若不超过 m，说明 mid 可行，尝试增大答案，否则减小答案。最终得到最大的最短跳跃距离。

预估耗时：



代码

```cpp
#include<iostream>
#include<vector>
using namespace std;

int main() {
    int l, n, m; cin >> l >> n >> m;
    vector<int> sto(n + 2);
    sto[0] = 0; sto[n + 1] = l;
    for(int i = 1; i <= n; ++i) cin >> sto[i];
    int left = 0, right = l;
    while(left < right) {
        int mid = (left + right + 1) / 2;
        int cnt = 0;
        int lastpos = 0;
        for(int i = 1; i <= n + 1; ++i){
            if(sto[i] - lastpos < mid){
                ++cnt;
                if(cnt > m) break;
            }else{
                lastpos = sto[i];
            }
        }
        if(cnt <= m){
            left = mid;
        } else {
            right = mid - 1;
        }
    }
    cout << left << endl;
    return 0;
}
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>


![img](imgs/M08210.png)


### M3488.距离最小相等元素查询

https://leetcode.cn/problems/closest-equal-element-queries/


思路：

思路： 使用哈希表 last 记录每个元素最近一次出现的下标。通过取模遍历两次数组，处理循环数组首尾相接的情况。
每次遇到相同元素时，计算两个下标之间的距离，并同时更新两者的最小距离。最后根据 queries 返回对应结果，若最小距离仍为 n，则返回 -1。

预估耗时：



代码

```python
class Solution:
    def solveQueries(self, nums: List[int], queries: List[int]) -> List[int]:
        n = len(nums)
        dist = [n] * n
        last = dict()
        for i in range(2 * n):
            num = nums[i % n]
            if num in last:
                j = last[num]
                d = i - j
                dist[i % n] = min(dist[i % n], d)
                dist[j % n] = min(dist[j % n], d)
            last[num] = i
        return [dist[i] if dist[i] < n else -1 for i in queries]
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M3488.png)



## 2. 学习总结和收获

<mark>如果作业题目简单，有否额外练习题目，比如：OJ“数算2026fall每日选做”、CF、LeetCode、洛谷等网站题目。</mark>

