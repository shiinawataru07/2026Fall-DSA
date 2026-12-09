# DSA 速记 2
## 目录
- [07-Graph](#07-graph)
    - [图的概念](#图的概念)
    - [图的存储结构](#图的存储结构)
    - [拓扑排序](#拓扑排序)
    - [强连通分量](#强连通分量)
    - [关键路径](#关键路径)
    - [最短路径](#最短路径)
    - [最小生成树](#最小生成树)
- [08-Sorting](#08-sorting)


## 07-Graph
### 图的概念
图 $G=<V,E>$ 由顶点集 $V$ 和边集 $E$ 组成。边可能会具有方向，将图分为有向图和无向图。同一对顶点多于一条边叫重边，顶点与自身相连的边叫自环。简单图下我们暂不考虑重边和自环。

顶点的度是指与该顶点相连的边的数量。对于有向图，顶点的入度是指指向该顶点的边的数量，出度是指从该顶点出发的边的数量。

从顶点 $u$ 到顶点 $v$ 的路径是指从 $u$ 出发，沿着边到达 $v$ 的顶点序列。路径的长度是指路径中边的数量。若路径的起点和终点相同，则称为回路。

无向图中，若任意两点之间都有路径，称图连通；极大的连通子图叫连通分量。有向图中，若任意两点之间都有路径，称图强连通；极大的强连通子图叫 **强连通分量（SCC, Strongly Connected Component）**。把有向边看作无向边可连通的情形为弱连通。

抽象如下：
```cpp
class Graph {                       // 图的抽象数据类型
public:
  int VerticesNum();                // 返回图的顶点个数
  int EdgesNum();                   // 返回图的边数
  Edge FirstEdge(int oneVertex);    // 返回依附于顶点 oneVertex 的第一条边
  Edge NextEdge(Edge preEdge);      // 返回与 preEdge 有相同顶点的下一条边
  bool setEdge(int fromVertex, int toVertex, int weight);  // 添加边
  bool delEdge(int fromVertex, int toVertex);              // 删除边
  bool IsEdge(Edge oneEdge);        // oneEdge 是否是边
  int FromVertex(Edge oneEdge);     // 返回 oneEdge 的始点
  int ToVertex(Edge oneEdge);       // 返回 oneEdge 的终点
  int Weight(Edge oneEdge);         // 返回 oneEdge 的权
};
```


### 图的存储结构
邻接矩阵是一个 $V\times V$ 的二维数组，不带权的图使用 $1$ 和 $0$ 表示是否有边，带权的图使用 $\infty$ 表示没有边。

空间为 $O(V^2)$，查找边的时间复杂度为 $O(1)$，插入和删除边的时间复杂度为 $O(1)$。找到一个节点的所有的邻接点的时间复杂度为 $O(V)$，适合稠密图以及需要频繁随机访问矩阵元素的算法。

邻接表在每个节点用一个链表储存它的所有出边。逆邻接表则在每个节点储存它的所有入边。

|---|邻接矩阵|邻接表|
|---|---|---|
|存储量|$O(V^2)$|$O(V+E)$|
|遍历 $v$ 的邻居|$O(V)$|$O(deg(v))$|
|查询 $(u,v)$ 是否有边|$O(1)$|$O(deg(u))$|
|DFS/BFS 全图|$O(V^2)$|$O(V+E)$|
|Dijkstra|$O(V^2)$|$O((V+E)\log V)$|

邻接矩阵：
```cpp
explicit Graph(std::size_t count) : adjacency_(count, std::vector<int>(count, infinity)) {
    for (std::size_t v = 0; v < count; ++v) adjacency_[v][v] = 0;
}
void add_edge(std::size_t from, std::size_t to, int weight) {
    adjacency_[from][to] = weight;
}
```

我们还可以设计十字链表来同时储存有向图的入边和出边。每个顶点有两个链表，一个储存它的出边，另一个储存它的入边。每条边有两个指针，一个指向它的出边链表中的下一个边，另一个指向它的入边链表中的下一个边。
```cpp
struct Edge {
    std::size_t tail;
    std::size_t head;
    Edge* same_tail_next;
    Edge* same_head_next;
    int weight;
};
struct Vertex {
    Edge* first_in = nullptr;
    Edge* first_out = nullptr;
};

void add_Edge (std::size_t tail, std::size_t head, int weight) {
    Edge* edge = new Edge{tail, head, nullptr, nullptr, weight};
    edge->same_tail_next = vertices_[tail].first_out;
    vertices_[tail].first_out = edge;
    edge->same_head_next = vertices_[head].first_in;
    vertices_[head].first_in = edge;
    ++edges_count_;
}
```

### 拓扑排序
一个无环的有向图称为 **有向无环图（DAG, Directed Acyclic Graph）**。如果顶点序列满足存在 $v_i$ 到 $v_j$ 的路径，则 $v_i$ 一定在 $v_j$ 前，称这样的序列为 **拓扑排序（topological sorting）**。

**Kahn 算法** 是求拓扑排序的一种方法，流程如下：
- 从有向图中寻找一个入度为 $0$ 的点（可以维护一个队列储存）
- 删除图中该顶点和所有以它为起点的边，重复

最终若图中还有顶点，则说明图中有环，无法拓扑排序。
```cpp
// 1.构建邻接表和入度数组
for (auto& e : edges) {
    graph[e.first].push_back(e.second);
    ++in_degree[e.second];
}
// 2. 将所有入度为 0 的顶点加入队列
for (int i = 0; i < n; ++i) if (in_degree[i] == 0) q.push(i);
// 3. BFS
while (!q.empty()) {
    int u = q.front(); q.pop();
    topo_order.push_back(u);
    for (int v : graph[u]) if (--in_degree[v] == 0) q.push(v);
}
// 4. 判环
if (topo_order.size() != n) return {};
```
求拓扑排序的另一种方法是 DFS 的结束时间逆序。若图中有环，则无法拓扑排序。

这些其实也都可以理解为求有向图内是否有环的算法。
求一个图有没有环的方法如下：
- 无向图，并查集：逐渐添加每一条边，维护并查集，若有两端已在同一集合说明有环
- 无向图，DFS：在 DFS 过程中，如果访问到一个已经访问过的节点，且该节点不是当前节点的父节点，则说明有环。
- 有向图，Kahn 算法
- 有向图，三色标记 DFS：白色表示未访问，灰色表示正在访问，黑色表示已访问。若在 DFS 过程中访问到灰色顶点，则说明有环。

### 强连通分量
接下来我们考量强连通分量，注意到把每个 SCC 缩成一个点一定是一个 DAG。

**Kosaraju 算法** 的流程如下：
- 对图进行 DFS，记录每个顶点的结束时间制作为一个栈
- 反转图中所有边的方向
- 不断出栈取未访问的顶点做 DFS，得到的每个 DFS 树就是一个强连通分量
```python
def kosaraju(n, adj):
    visited = [False] * n
    stack = []
    def dfs1(u):
        visited[u] = True
        for v in adj[u]:
            if not visited[v]:
                dfs1(v)
        stack.append(u)
    for i in range(n):
        if not visited[i]:
            dfs1(i)
    radj = [[] for _ in range(n)]
    for u in range(n):
        for v in adj[u]:
            radj[v].append(u)
    def dfs2(u, comp):
        visited[u] = True
        comp.append(u)
        for v in radj[u]:
            if not visited[v]:
                dfs2(v, comp)
    visited = [False] * n
    sccs = []
    while stack:
        u = stack.pop()
        if not visited[u]:
            sccs.append([])
            dfs2(u, sccs[-1])
    return sccs
```
这个算法的原理在于：假定有 scc1 和 scc2 两个强连通分量，若存在一条边从 scc1 指向 scc2，则在第一次 DFS 中，scc1 的所有顶点的结束时间都比 scc2 的所有顶点的结束时间晚。
反向后，从 scc1 出发的 DFS 只能访问到 scc1 内的顶点，无法访问到 scc2 内的顶点。

**Tarjan 算法** 的流程如下：
- 用 `dfn` 记录每个节点第一次被访问的时间戳，`low` 记录每个节点通过 DFS 子树出发经一条指向仍在栈中的节点的边能到达的最早时间戳
- 栈储存已访问但还未归入 scc 的节点

```python
def tarjan(n, adj):
    dfn, low = [-1] * n, [0] * n
    on_stack = [False] * n
    stks, sccs = [], []
    t = 0
    def dfs(u):
        nonlocal t
        dfn[u] = low[u] = t
        t += 1
        stks.append(u)
        on_stack[u] = True
        for v in adj[u]:
            if dfn[v] == -1:
                dfs(v)
                low[u] = min(low[u], low[v])
            elif on_stack[v]:
                low[u] = min(low[u], dfn[v])
        if dfn[u] == low[u]:
            scc = []
            while True:
                v = stks.pop()
                on_stack[v] = False
                scc.append(v)
                if v == u:
                    break
            sccs.append(scc)
    for i in range(n):
        if dfn[i] == -1:
            dfs(i)
    return sccs
```


### 关键路径
我们假设每条边记录一个活动，边权为其耗时，则 $ve(v)$ 表示顶点 $v$ 的最早发生时间，$vl(v)$ 表示顶点 $v$ 的最晚发生时间。
对于活动 $(u,v)$，其最早开始时间为 $ve(u)$，最晚开始时间为 $vl(v)-w(u,v)$，则该活动的总时差为 $vl(v)-w(u,v)-ve(u)$。若总时差为 $0$，则该活动在关键路径上。

先按拓扑排序求 $ve(v)$，再按拓扑排序逆序求 $vl(v)$。

### 最短路径
给定图 $G=<V,E>$，每条边有一个权值 $w(u,v)\ge 0$，求从顶点 $s$ 到其余顶点的最短路径。

**Dijkstra 算法** 是这样的：
维护一个已经确定最短距离的顶点集 $S$，初始化 $S=\{s\}$，并初始化 $d[v]=w(s,v)$，若 $(s,v)\notin E$ 则 $d[v]=\infty$。
每次从 $V-S$ 中选取 $d[u]$ 最小的顶点 $u$，并将其加入 $S$。然后对所有 $(u,v)\in E$，$d[v]=\min(d[v], d[u]+w(u,v))$。

稠密图时，使用邻接矩阵，时间复杂度为 $O(V^2)$。稀疏图时，使用邻接表和优先队列，时间复杂度为 $O((V+E)\log V)$。

```python
import heapq
def dijkstra(n, adj, s):
    dist = [float('inf')] * n
    dist[s] = 0
    pq = [(0, s)]
    while pq:
        d, u = heapq.heappop(pq)
        if d > dist[u]:
            continue
        for v, w in adj[u]:
            if dist[v] > dist[u] + w:
                dist[v] = dist[u] + w
                heapq.heappush(pq, (dist[v], v))
    return dist
```

给定图 $G=<V,E>$，每条边有一个权值 $w(u,v)$，求从顶点 $s$ 到其余顶点的最短路径。

**Bellman-Ford 算法** 是这样的：
初始化 $dist[v]=\infty$，$dist[s]=0$。对所有边 $(u,v)\in E$，若 $dist[u]+w(u,v)<dist[v]$，则更新 $dist[v]=dist[u]+w(u,v)$。重复 $|V|-1$ 次。
如果在第 $|V|-1$ 次更新后仍有 $dist[v]>dist[u]+w(u,v)$，则说明图中存在负权回路。

通常使用边组的形式存储图，时间复杂度为 $O(VE)$。

给定图 $G=<V,E>$，每条边有一个权值 $w(u,v)$，求任意顶点对 $(u,v)$ 的最短路径。

**Floyd-Warshall 算法** 是这样的：
初始化 $dist[u][v]=w(u,v)$，若 $(u,v)\notin E$ 则 $dist[u][v]=\infty$，$dist[v][v]=0$。
用 $dist^{(k)}[u][v]$ 表示只允许经过顶点 $1,2,\ldots,k$ 的最短路径长度，则有：
$$dist^{(k)}[u][v]=\min(dist^{(k-1)}[u][v], dist^{(k-1)}[u][k]+dist^{(k-1)}[k][v])$$
每轮循环更新所有边能否用新引入的顶点 $k$ 作为中间点缩短路径。最终 $dist^{(n)}[u][v]$ 就是任意顶点对 $(u,v)$ 的最短路径长度。如果存在 $dist^{(n)}[u][u]<0$，则说明图中存在负权回路。

空间复杂度为 $O(V^2)$，时间复杂度为 $O(V^3)$。

### 最小生成树
生成树是一个连通图的极大无环子图。**最小生成树（MST，Minimum-cost Spanning Tree）** 是指所有生成树中边权和最小的生成树。

注意有 MST 性质，若 $U$ 是图 $G$ 的一个顶点子集，$E(U)$ 是所有连接 $U$ 和 $V-U$ 的边的集合，则 $E(U)$ 中权值最小的边一定在某个 MST 中。

**Prim 算法** 是这样的：
维护 $visited$ 记录哪些顶点已经加入 MST，$dist[v]$ 记录从已加入顶点到 $v$ 的最小边权。初始化 $visited[s]=true$，$dist[v]=w(s,v)$。
每一轮选择尚且未加入 MST 且 $dist[u]$ 最小的顶点 $u$，将其加入 MST，并更新所有邻接顶点 $v$ 的 $dist[v]=\min(dist[v], w(u,v))$。

稠密图时使用邻接矩阵，时间复杂度为 $O(V^2)$。稀疏图时使用邻接表和优先队列，时间复杂度为 $O((V+E)\log V)$。

**Kruskal 算法** 是这样的：
将所有边按权值从小到大排序，初始化一个管理顶点所在连通分量的并查集。从小到达遍历权值最小的边 $(u,v)$，若 $u$ 和 $v$ 不在同一集合中，则将其加入 MST，并将 $u$ 和 $v$ 合并到同一集合中。成功加入 $|V|-1$ 条边后，MST 构造完成。

总时间复杂度为 $O(N+E\log E)$，通常实现在边组上。

## 08-Sorting
### 简单排序算法
**冒泡排序（Bubble Sort）**：从前往后比较相邻的两个元素，前者大就交换。一趟走完，最大的元素像气泡一样“冒”到末尾；对剩下的前 $n-1$ 个元素重复，直到全部有序。