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
    - [简单排序算法](#简单排序算法)
    - [归并排序](#归并排序)
    - [快速排序](#快速排序)
    - [分配排序](#分配排序)
- [09-文件管理与外排序](#09-文件管理与外排序)
    - [置换选择排序](#置换选择排序)
    - [多路归并](#多路归并)
- [10-检索](#10-检索)
    - [线性表的检索](#线性表的检索)
    - [集合的检索](#集合的检索)
    - [散列方法](#散列方法)
- [Tips](#Tips)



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
```cpp
void bubble_sort(std::vector<int>& arr) {
    const int n = arr.size();
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break; // 如果某轮没有发生交换，说明已经有序
    }
}
```
时间复杂度：最好 $O(n)$，最坏 $O(n^2)$，平均 $O(n^2)$。空间复杂度：$O(1)$。稳定。

**选择排序（Selection Sort）**：每一趟从未排序的元素中选择最小的元素放到已排序的末尾。
```cpp
void selection_sort(std::vector<int>& arr) {
    const int n = arr.size();
    for (int i = 0; i < n - 1; ++i) {
        int min_index = i;
        for (int j = i + 1; j < n; ++j) {
            if (arr[j] < arr[min_index]) min_index = j;
        }
        std::swap(arr[i], arr[min_index]);
    }
}
```
时间复杂度均为 $O(n^2)$。空间复杂度：$O(1)$。不稳定。

**插入排序（Insertion Sort）**：像打扑克牌时理牌。把第一个元素看作有序区，之后每次取无序区的第一个元素，在有序区中从右往左找到它的位置插进去。
```cpp
void insertion_sort(std::vector<int>& arr) {
    const int n = arr.size();
    for (int i = 1; i < n; ++i) {
        const int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}
```
时间复杂度：最好 $O(n)$，最坏 $O(n^2)$，平均 $O(n^2)$。更精确的说为 $O(n+d)$，其中 $d$ 是逆序对的个数。空间复杂度：$O(1)$。稳定。

插入排序在小规模、基本有序的情况下表现良好。可以用作更复杂排序算法的子过程。

**希尔排序（Shell Sort）**：插入排序的改进版。插入排序只能一步步挪动，希尔排序选取一个增量序列 $t_1>t_2>\ldots>t_k=1$，对每个增量 $t_i$，让所有相隔 $t_i$ 的元素组成一个子序列，对每个子序列进行插入排序。最后一趟增量为 $1$，就是普通的插入排序。
```cpp
void shell_sort(std::vector<int>& arr, const std::vector<int>& gaps) {
    const int n = arr.size();
    for (int gap : gaps) {
        for (int i = gap; i < n; ++i) {
            const int key = arr[i];
            int j = i;
            while (j >= gap && arr[j - gap] > key) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = key;
        }
    }
}
```
希尔排序的时间复杂度会取决于增量序列的选择。使用 shell 原始增量序列 $n/2, n/4, \ldots, 1$，最坏时间复杂度为 $O(n^2)$。
使用 Hibbard 增量序列 $1, 3, 7, \ldots, 2^k-1$，最坏时间复杂度为 $O(n^{3/2})$。
使用 Pratt 增量序列，时间复杂度为 $O(n\log^2 n)$。使用 Tokuda 增量序列，时间复杂度为 $O(n^{1.25})$。
已有序列的希尔排序时间复杂度为 $O(n\log n)$。空间复杂度：$O(1)$。不稳定。

### 归并排序
自顶向下的归并排序是一种分治算法。将序列分为两半，分别排序后再合并。递归的终止条件是子序列长度为 $1$。
为防止每层复制数据传递新列表，我们引入辅助数组 `buf`。
```cpp
// 合并 arr[left, mid) 和 arr[mid, right) 到 buf[left, right)
void merge(std::vector<int>& arr, std::vector<int>& buf, int left, int mid, int right) {
    int i = left, j = mid, k = left;
    while (i < mid && j < right) buf[k++] = (arr[j] < arr[i]) ? arr[j++] : arr[i++];
    while (i < mid) buf[k++] = arr[i++];
    while (j < right) buf[k++] = arr[j++];
    for (int l = left; l < right; ++l) arr[l] = buf[l];
}
void merge_sort(std::vector<int>& arr, std::vector<int>& buf, int left, int right) {
    if (right - left <= 1) return;
    int mid = left + (right - left) / 2;
    merge_sort(arr, buf, left, mid);
    merge_sort(arr, buf, mid, right);
    merge(arr, buf, left, mid, right);
}
```
时间复杂度均为 $T(n)=2T(n/2)+O(n)$，解得 $T(n)=O(n\log n)$。空间复杂度为 $O(n)$。稳定。

优化点如下：
- 当子序列长度小于某个阈值时，使用插入排序代替归并排序。
- 当 `arr[mid-1] <= arr[mid]` 时，说明两段已经有序，无需合并。
- Sedgewick 的哨兵归并。

也有不依赖递归的实现方式：
```cpp
void merge_sort(std::vector<int>& arr) {
    const int n = arr.size();
    std::vector<int> buf(n);
    for (int width = 1; width < n; width *= 2) {
        for (int lo = 0; lo + width < n; lo += 2 * width) {
            int mid = lo + width;
            int hi = std::min(lo + 2 * width, n);
            int i = lo, j = mid, k = lo;
            while (i < mid && j < hi) buf[k++] = (arr[j] < arr[i]) ? arr[j++] : arr[i++];
            while (i < mid) buf[k++] = arr[i++];
            while (j < hi) buf[k++] = arr[j++];
            std::copy(buf.begin() + lo, buf.begin() + hi, arr.begin() + lo);
        }
    }
}
```
归并排序可以用来对逆序对进行计数。每次合并时，若 `arr[i] > arr[j]`，则说明 `arr[i]` 和 `arr[j]` 之间的所有元素都比 `arr[j]` 大，因此逆序对的数量增加 `mid - i`。

在链表上的排序，归并排序是最优的选择。因为链表不支持随机访问，快速排序和堆排序都不适合。归并排序可以在 $O(n\log n)$ 时间内完成，并且只需要 $O(1)$ 的额外空间（如果使用递归则需要 $O(\log n)$ 的栈空间）。

先使用快慢指针找到链表的中点，然后递归地对两半进行归并排序，最后合并两个有序链表。

对于 k 路归并，我们可以维护一个堆来储存每个有序子序列的当前最小元素。每次从堆中取出最小元素，并将其所在的子序列的下一个元素加入堆。重复这个过程，直到所有子序列都被合并。

### 快速排序
快速排序也是一种分治算法。选择一个基准元素，将序列划分为两部分，一部分小于基准元素，另一部分大于基准元素，然后对这两部分递归地进行快速排序。把基准放到最终位置并返回它的下标。

第一种写法是 Hoare 式的成对交换，用 left 从左向右扫描找到第一个大于基准元素的元素，right 从右向左扫描找到第一个小于基准元素的元素，然后交换它们。指针交错时，right 指向最后一个不大于基准元素的元素，交换基准元素和 right 指向的元素。
```cpp
int partition(std::vector<int>& arr, int lo, int hi) {
    int pivot = arr[lo];
    int left = lo + 1, right = hi;
    while (true) {
        while (left <= right && arr[left] <= pivot) ++left;
        while (left <= right && arr[right] >= pivot) --right;
        if (left > right) break;
        std::swap(arr[left], arr[right]);
    }
    std::swap(arr[lo], arr[right]);
    return right;
}
```

第二种写法是 Lomuto 分割法，单向扫描。使用末元素当基准元素，慢指针 boundary 和快指针 i 从左向右扫描，遇到小于基准元素的元素就与 boundary 交换，boundary 向右移动一位。扫描结束后，把基准元素和 boundary 交换。
```cpp
int partition(std::vector<int>& arr, int lo, int hi) {
    int pivot = arr[hi];
    int boundary = lo;
    for (int i = lo; i < hi; ++i) {
        if (arr[i] < pivot) std::swap(arr[i], arr[boundary++]);
    }
    std::swap(arr[boundary], arr[hi]);
    return boundary;
}
```

时间复杂度：最好 $O(n\log n)$，最坏 $O(n^2)$，平均 $O(n\log n)$。空间复杂度为 $O(\log n)$。不稳定。

假设我们只需要找到第 k 小的元素，而不需要对整个数组排序。我们可以使用 **快速选择算法（Quickselect）** ，它是快速排序的一个变种。快速选择的基本思想是：
选择一个基准元素，并将数组进行三路划分，划分为小于基准元素、等于基准元素和大于基准元素的三部分。然后根据 k 的位置决定下一步：
- 如果 k 小于小于基准元素部分的大小，则在小于基准元素部分递归查找。
- 如果 k 在等于基准元素部分，则直接返回基准元素。
- 如果 k 大于小于基准元素部分的大小，则在大于基准元素部分递归查找，调整 k 的值。

树排序是将元素插入到二叉搜索树中，然后进行中序遍历得到有序序列。时间复杂度为 平均 $O(n\log n)$，最坏 $O(n^2)$，若采用 cpp 的 multiset（红黑树）或 AVL 树则最坏时间复杂度为 $O(n\log n)$，空间复杂度为 $O(n)$。稳定。

### 分配排序
可以证明出来，基于比较的排序算法的时间复杂度下界为 $O(n\log n)$。因此我们需要使用非比较的排序算法：
把算法的执行逻辑画成一个决策树，每个叶子节点对应一个可能的排列。对于 n 个不同的元素，决策树至少有 $n!$ 个叶子节点，因此决策树的高度至少为 $\log(n!)$，即 $\Omega(n\log n)$。

计数排序是当整数且范围不大时的排序算法。统计每个元素出现的次数，然后按顺序输出。
```cpp
void counting_sort(std::vector<int>& arr, int max_value) {
    std::vector<int> count(max_value + 1, 0);
    for (int num : arr) ++count[num];
    int index = 0;
    for (int i = 0; i <= max_value; ++i) {
        while (count[i]-- > 0) arr[index++] = i;
    }
}
```
时间复杂度为 $O(n+k)$，空间复杂度为 $O(k)$，其中 $k$ 是最大值。稳定。

桶排序是将元素分到不同的桶中，每个桶内使用其他排序算法排序，最后按顺序输出。时间复杂度为 $O(n+k)$，空间复杂度为 $O(n+k)$，其中 $k$ 是桶的数量。稳定。

基数排序是指，当值域较大时，将元素按位数分组，从低位到高位依次排序。每一位使用稳定的排序算法（如计数排序）进行排序。时间复杂度为 $O(d(n+k))$，空间复杂度为 $O(n+k)$，其中 $d$ 是最大位数，$k$ 是每一位的取值范围。稳定。

```python
def radix_sort(arr):
    digits = len(str(max(arr)))
    for d in range(digits):
        buckets = [[] for _ in range(10)]
        for num in arr:
            digit = (num // (10 ** d)) % 10
            buckets[digit].append(num)
        arr = [num for bucket in buckets for num in bucket]
    return arr
```

## 09-文件管理与外排序
外排序分为两个阶段：
1. 生成初始归并段（顺串）：分批读入数据，在内存中排序，再写回磁盘。
2. 多次归并：把已经有序的小文件合并成越来越大的有序文件。

假设每个顺串数量为 $M$，每次归并 $k$ 个顺串，则归并的趟数为 $\lceil \log_k M \rceil$。

于是我们可以减少顺串的数量或增加每次归并的顺串数量来减少归并的趟数。
### 置换选择排序
普通分批排序存在一个问题：如果内存只能放 $M$ 条记录，那么每个初始顺串最多只有 $M$ 条记录。置换选择排序维护一个最小堆。边输出数据，边从磁盘读入新的数据，若新数据大于堆顶元素，则将其加入堆中，否则将其冻结放入下一个顺串中。这样可以生成比内存容量更长的顺串。

顺串平均长度为 $2M$。

### 多路归并
假设文件有 $N$ 条记录，每页容纳 $B$ 条记录，归并趟数为 $h$，则 IO 次数约为：
$$2\left\lceil \frac{N}{B} \right\rceil (h+1)$$
归并时最佳归并树为哈夫曼树，也就是每次选取最小的 $k$ 个顺串进行归并。

在进行 $k$ 路归并时，如果每次都遍历每个顺串的最小元素来找到最小值消耗太大。引入选择树/竞赛树。

**赢者树** 的叶子节点为每个顺串的索引，内部节点存储两个子节点中较小的元素对应的树的索引。根节点存储所有顺串中最小的元素对应的索引。每次输出根节点的元素后，从该顺串中取出下一个元素，并沿着路径更新树。

**败者树** 不同在于内部节点存储两个子节点中较大的元素对应的树的索引。根节点存储所有顺串中最小的元素对应的索引。

当冠军被替换时，只需要比较替换者和先前冠军所战胜的败者，一路往上即可。

## 10-检索
**平均检索长度（ASL, Average Search Length）** 是指在查找成功或失败时，平均需要访问的结点数。假设有 $n$ 个关键字，$p_i$ 为第 $i$ 个关键字被查找的概率，$q_i$ 为第 $i$ 个关键字不存在时被查找的概率，则：
$$ASL_{success} = \sum_{i=1}^{n} p_i \cdot d_i$$
$$ASL_{unsuccess} = \sum_{i=1}^{n} q_i \cdot d_i$$

### 线性表的检索
朴素的顺序检索遍历一遍元素：
$$ASL_{success} = \frac{1+2+\cdots+n}{n} = \frac{n+1}{2}$$
$$ASL_{unsuccess} = n$$
最好时间复杂度为 $O(1)$，最坏时间复杂度为 $O(n)$，平均时间复杂度为 $O(n)$。

监视哨法在顺序检索中，在数组末尾额外预留一个位置填充待检索的元素，这样在检索过程中就不需要检查是否越界。若检索到哨兵位置，则说明元素不存在。减少常数时间开销。

**二分检索** 适用于有序表。每次将查找范围缩小一半，直到找到元素或范围为空。
```cpp
int binary_search(const std::vector<int>& arr, int target) {
    int left = 0, right = arr.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1; // not found
}
```
时间复杂度为 $O(\log n)$。

分块检索是将数据分为若干块，每块记录块内数据的最大值，块内无序而块间有序，每块内使用顺序检索，块间使用二分检索。适用于数据量大且内存有限的情况。

### 集合的检索
集合有着不同实现方式：

| 底层数据结构 | 查询复杂度 | 插入复杂度 | 删除复杂度 |
|---|---:|---:|---:|
| 无序数组 | $O(n)$ | $O(n)$ | $O(n)$ |
| 有序数组 | $O(\log n)$ | $O(n)$ | $O(n)$ |
| 平衡搜索树 | $O(\log n)$ | $O(\log n)$ | $O(\log n)$ |
| 散列表 | 平均 $O(1)$ | 平均 $O(1)$ | 平均 $O(1)$ |
| 位向量 | $O(1)$ | $O(1)$ | $O(1)$ |

对于位向量，是指用每一位的 0/1 来表示集合中是否包含某个元素。使用位运算即可完成各类操作。

### 散列方法
散列表直接根据关键码计算它应该存放的位置。
可能会发生两个关键码计算出相同的散列地址，这种情况称为 **冲突（collision）**。因此我们需要设计好的散列函数和冲突解决方法。

1. 余数法：$h(k)=k \mod m$，其中 $m$ 是散列表的大小。通常选择 $m$ 为质数，以减少冲突。

2. 乘余整除法：$h(k)=\lfloor m(kA \mod 1) \rfloor$，其中 $A$ 是一个常数，$0<A<1$。Knuth 建议使用 $A=(\sqrt{5}-1)/2$。

3. 平方取中法：将关键码平方后取中间的几位作为散列地址。

4. 基数转换法：将关键码转换为另一种进制后取某些位作为散列地址。

5. 折叠法：将关键码分成若干段，然后将这些段相加或异或得到散列地址。

5. ELFHash：一种字符串散列算法。

开散列方法：当发生冲突时，我们可以不改变关键码所属的桶，而是在桶中放入多个元素。

闭散列方法：当发生冲突时，我们可以将冲突的元素放入散列表的其他位置，并通过某种方式找到它们。我们定义探查序列：
$$d_i=(h(k)+p(k,i)) \mod m$$
线性探查为：$p(k,i)=i$，即发生冲突时，依次检查下一个位置。容易产生聚集现象。

可以令 $p(k, i)=ci$ 为固定步长，需要满足 $\gcd(c,m)=1$，否则可能无法访问到所有位置。


## Tips
1. 归并排序的时候，如果想要保证稳定性，归并时，若两个元素相等，应该先放左边的元素。
2. 数据量大的时候记得开 `long long`，避免溢出。

### STL
```cpp
// 快速输入输出
std::ios::sync_with_stdio(false);
std::cin.tie(nullptr);

// 动态数组
vector<int> vec(num, val); // 初始化大小为 num，值为 val 的 vector
vector<int> vec2(vec); // 复制 vec 的内容到 vec2
vec.push_back(x); // 在末尾添加元素 x
vec.pop_back(); // 删除末尾元素
vec.front(); // 返回第一个元素
vec.back(); // 返回最后一个元素
vec[i] // 返回第 i 个元素
vec.size() // 返回 vector 的大小
vec.empty() // 判断 vector 是否为空
vec.clear() // 清空 vector
vec.resize(num, val) // 改变 vector 的大小为 num，若增大则新元素值为 val
vec.reserve(num) // 改变 vector 的容量为 num，若增大则不改变大小

vec.assign(num, val) // 将 vector 的大小改变为 num，所有元素值为 val
vec.insert(vec.begin() + i, val) // 在第 i 个位置插入元素 val
vec.erase(vec.begin() + i) // 删除第 i 个元素
vec.erase(vec.begin() + i, vec.begin() + j) // 删除第 i 到 j-1 个元素

// 栈
stack<int> stk; // 初始化一个空栈
stk.push(x); // 入栈元素 x
stk.pop(); // 出栈
stk.top(); // 返回栈顶元素
stk.empty(); // 判断栈是否为空
stk.size(); // 返回栈的大小

// 队列
queue<int> q; // 初始化一个空队列
q.push(x); // 入队元素 x
q.front(); // 返回队首元素
q.back(); // 返回队尾元素
q.pop(); // 出队
q.empty(); // 判断队列是否为空
q.size(); // 返回队列的大小

// 双端队列
deque<int> dq; // 初始化一个空双端队列
q.push_back(x); // 在队尾添加元素 x
q.push_front(x); // 在队首添加元素 x
q.pop_back(); // 删除队尾元素
q.pop_front(); // 删除队首元素
q.front(); // 返回队首元素
q.back(); // 返回队尾元素
q[i] // 返回第 i 个元素
q.empty() // 判断双端队列是否为空
q.size() // 返回双端队列的大小
q.clear() // 清空双端队列

// 双向链表
list<int> lst; // 初始化一个空双向链表
lst.push_back(x); // 在链表末尾添加元素 x
lst.push_front(x); // 在链表开头添加元素 x
lst.pop_back(); // 删除链表末尾元素
lst.pop_front(); // 删除链表开头元素
lst.insert(it, x) // 在迭代器 it 指向的位置插入元素 x
lst.erase(it) // 删除迭代器 it 指向的元素
lst.remove(x) // 删除链表中所有值为 x 的元素
lst.sort(); // 对链表进行排序
lst.reverse(); // 反转链表
lst.unique(); // 删除链表中连续重复的元素

// 优先队列
priority_queue<int> pq; // 初始化一个空优先队列，默认大顶堆
priority_queue<int, vector<int>, greater<int>> pq; // 初始化一个空优先队列，小顶堆
priority_queue<int, vector<int>, decltype(cmp)> pq(cmp); // 初始化一个空优先队列，自定义比较函数 auto cmp = [](int a, int b) { return a > b; };

// 集合
set<int> st; // 初始化一个空有序集合
set<int, greater<int>> st; // 初始化一个空有序集合，按降序排列
st.insert(x); // 插入元素 x
st.erase(x); // 删除元素 x
st.count(x) // 判断元素 x 是否存在，存在返回 1，不存在返回 0
st.find(x) // 查找元素 x，返回迭代器，不存在则返回 st.end()
s.size() // 返回集合大小
s.empty() // 判断集合是否为空
s.clear() // 清空集合

*s.begin() // 返回集合中最小的元素
*s.rbegin() // 返回集合中最大的元素

unordered_set<int> ust; // 初始化一个空无序集合，底层使用哈希表

multiset<int> mst; // 初始化一个空多重集合
mst.erase(x) // 删除所有值为 x 的元素
auto it = mst.find(x); if (it != mst.end()) mst.erase(it); // 删除一个值为 x 的元素
mst.upper_bound(*it) // 返回第一个严格大于 it 指向元素的迭代器，遍历时使用它防止重复遍历相同元素

// 映射
map<int, int> mp; // 初始化一个空映射
mp[x] = y; // 插入键值对 (x, y)
mp.insert({x, y}); // 插入键值对 (x, y)
mp.erase(x); // 删除键为 x 的元素
mp.count(x) // 判断键为 x 的元素是否存在，存在返回 1，不存在返回 0
mp.find(x) // 查找键为 x 的元素，返回迭代器，不存在则返回 mp.end()
for (auto& [key, value] : mp) { /* 遍历键值对 */ } // C++17 结构化绑定遍历映射

unordered_map<int, int> ump; // 初始化一个空无序映射，底层使用哈希表

// 对和元组
pair<int, int> p = {x, y}; // 初始化一个键值对 (x, y)
p.first // 返回键
p.second // 返回值
auto p = make_pair(x, y); // 初始化一个键值对 (x, y)
auto [key, value] = p; // C++17 结构化绑定

tuple<int, int, int> t = {x, y, z}; // 初始化一个三元组 (x, y, z)
get<0>(t) // 返回第一个元素
get<1>(t) // 返回第二个元素
get<2>(t) // 返回第三个元素
auto [x, y, z] = t; // C++17 结构化绑定

// 字符串
string str = "hello"; // 初始化一个字符串
str.size() // 返回字符串长度
str.empty() // 判断字符串是否为空
str.clear() // 清空字符串
str.front() // 返回字符串第一个字符
str.back() // 返回字符串最后一个字符
str += " world"; // 拼接字符串
str.push_back('!'); // 在字符串末尾添加字符
str.pop_back(); // 删除字符串末尾字符
str.substr(pos, len) // 返回从 pos 开始长度为 len 的子串
str.find(sub, start) // 从 start 开始查找子串 sub，返回起始位置，未找到返回 string::npos
int num = stoi(str); // 将字符串转换为整数
string str = to_string(num); // 将整数转换为字符串

getline(cin, str); // 读取一行字符串，包括空格，前面的 cin 会读取到换行符，需要注意，所以要加 cin.ignore() 忽略换行符

// 迭代器
next(it) // 返回迭代器 it 的下一个位置
prev(it) // 返回迭代器 it 的上一个位置

// 算法
sort(vec.begin(), vec.end()); // 升序排序
sort(vec.begin(), vec.end(), greater<int>()); // 降序排序
sort(vec.begin(), vec.end(), cmp); // 自定义排序，cmp 为比较函数
sort(vec.begin(), vec.end(), [](int a, int b) { return a > b; }); // 自定义排序，lambda 表达式
stable_sort(vec.begin(), vec.end()); // 稳定排序

reverse(vec.begin(), vec.end()); // 反转
min(a, b) // 返回较小值
max(a, b) // 返回较大值
int mn = *min_element(vec.begin(), vec.end()); // 返回最小元素
int mx = *max_element(vec.begin(), vec.end()); // 返回最大元素
auto it = lower_bound(vec.begin(), vec.end(), x); // 返回第一个不小于 x 的迭代器
auto it = upper_bound(vec.begin(), vec.end(), x); // 返回第一个大于 x 的迭代器
auto it = find(vec.begin(), vec.end(), x); // 查找元素 x，返回迭代器，不存在则返回 vec.end()
int count = count(vec.begin(), vec.end(), x); // 统计元素 x 出现的次数
auto it = find_if(vec.begin(), vec.end(), [](int x) { return x > 0; }); // 查找第一个满足条件的元素，返回迭代器
int count = count_if(vec.begin(), vec.end(), [](int x) { return x > 0; }); // 统计满足条件的元素个数

nth_element(vec.begin(), vec.begin() + k - 1, vec.end()); // 将第 k 小的元素放到 vec[k - 1], 并保证 vec[0..k-2] <= vec[k - 1] <= vec[k..n-1]
fill(vec.begin(), vec.end(), x); // 将 vec 所有元素赋值为 x
merge(vec1.begin(), vec1.end(), vec2.begin(), vec2.end(), back_inserter(vec3)); // 合并两个有序数组到 vec3

// numeric
int sum = accumulate(v.begin(), v.end(), 0); // 计算 v 中所有元素的和，初始值为 0
int d = gcd(a, b); // 计算 a 和 b 的最大公约数

// 位向量
bitset<32> bs; // 初始化一个 32 位的位向量
bs.set(i); // 将第 i 位设置为 1
bs.reset(i); // 将第 i 位设置为 0
bs.flip(i); // 将第 i 位取反
bs.test(i); // 判断第 i 位是否为 1
bs.count(); // 返回位向量中 1 的个数
bs.any(); // 判断位向量中是否有 1
bs.none(); // 判断位向量中是否全为 0
bs.all(); // 判断位向量中是否全为 1

// lambda 表达式
auto f = [x](int y) { return x + y; }; // 定义一个 lambda 表达式，返回两个整数的和，[x] 表示捕获外部变量 x，[&] 表示按引用捕获所有外部变量，[=] 表示按值捕获所有外部变量