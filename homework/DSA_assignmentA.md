# DSA Assignment #A: 排序、MST

*Updated: 2026-11-12 12:38 (GMT+8)*  
*完成学生：<mark>张然博，信息科学技术学院</mark>*



>**说明：**
>
>内容要求：每个题目包含：**解题思路**（可选）、**源代码**、**Accepted 截图**、**预估耗时**（可选）。
>



## 1. 题目

### 02299:Ultra-QuickSort

merge sort, http://cs101.openjudge.cn/practice/02299/


思路：

利用归并排序求逆序对数量。递归将数组分成左右两部分，在合并时，若 a[i] > a[j]，则左半部分从 i 到 mid 的所有元素都大于 a[j]，因此逆序对数量增加 mid - i + 1。最终完成排序并统计所有逆序对。

预估耗时：



代码

```cpp
#include<iostream>
#include<vector>
using namespace std;

long long cnt = 0;
void mergesort(vector<int>& a, int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    mergesort(a, l, mid);
    mergesort(a, mid + 1, r);
    vector<int> temp(r - l + 1);
    int i = l, j = mid + 1, k = 0;
    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) temp[k++] = a[i++];
        else{
            temp[k++] = a[j++];
            cnt += mid - i + 1;
        }
    }
    while (i <= mid) temp[k++] = a[i++];
    while (j <= r) temp[k++] = a[j++];
    for (int i = 0; i < k; i++) a[l + i] = temp[i];
}

int main() {
    int n;
    while(cin >> n) {
        if (n == 0) break;
        vector<int> a(n);
        cnt = 0;
        for (int i = 0; i < n; i++) cin >> a[i];
        mergesort(a, 0, n - 1);
        cout << cnt << endl;
    }
}
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M02299.png)



### M75. 颜色分类

sorting, https://leetcode.cn/problems/sort-colors/


思路：

采用三指针法（荷兰国旗算法），left 指向 0 的存放位置，right 指向 2 的存放位置，i 用于遍历数组。遇到 0 就与 left 交换，遇到 2 就与 right 交换，遇到 1 则直接跳过。与 right 交换后，i 不移动，因为交换过来的元素还未判断。

预估耗时：



代码

```python
class Solution:
    def sortColors(self, nums: list[int]) -> None:
        """
        Do not return anything, modify nums in-place instead.
        """
        n = len(nums)
        left, right, i = 0, n - 1, 0
        while i <= right:
            if nums[i] == 0:
                nums[i], nums[left] = nums[left], nums[i]
                left += 1
                i += 1
            elif nums[i] == 2:
                nums[i], nums[right] = nums[right], nums[i]
                right -= 1
            else:
                i += 1
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>


![img](imgs/M75.png)


### M215. 数组中的第K个最大元素

sorting, https://leetcode.cn/problems/kth-largest-element-in-an-array/


思路：

采用随机快速选择算法，先将第 k 大元素转换为升序排列后下标为 n - k 的元素。随机选取基准值，通过双指针划分数组，使基准值左侧元素不大于它，右侧元素不小于它。根据基准值最终下标与目标下标的大小关系，不断缩小查找范围，直到找到目标元素。

预估耗时：



代码

```python
class Solution:
    def partition(self, nums: List[int], left: int, right: int) -> int:
        i = randint(left, right)
        pivot = nums[i]
        nums[i], nums[left] = nums[left], nums[i]
        i, j = left + 1, right
        while True:
            while i <= j and nums[i] < pivot: i += 1
            while i <= j and nums[j] > pivot: j -= 1
            if i >= j: break
            nums[i], nums[j] = nums[j], nums[i]
            i += 1
            j -= 1
        nums[left], nums[j] = nums[j], nums[left]
        return j

    def findKthLargest(self, nums: List[int], k: int) -> int:
        n = len(nums)
        tg = n - k
        left, right = 0, n - 1
        while True:
            i = self.partition(nums, left, right)
            if i == tg: return nums[i]
            if i > tg: right = i - 1
            else: left = i + 1
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>


![img](imgs/M215.png)


### T23. 合并 K 个升序链表

heap, https://leetcode.cn/problems/merge-k-sorted-lists/


思路：

采用最小堆合并 k 个有序链表。首先将所有非空链表的头节点加入最小堆，每次取出堆中值最小的节点，接到结果链表末尾，并将该节点的下一个节点加入堆中。重复操作直到堆为空，最终返回合并后的有序链表。堆中使用链表编号 i 避免节点值相同时直接比较节点对象。

预估耗时：



代码

```python
import heapq
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next
class Solution:
    def mergeKLists(self, lists: list[ListNode | None]) -> ListNode | None:
        heap = [(node.val, i, node) for i, node in enumerate(lists) if node]
        heapq.heapify(heap)
        dummy = cur = ListNode(0)
        while heap:
            _, i, node = heapq.heappop(heap)
            cur.next = node
            cur = cur.next
            if node.next: heapq.heappush(heap, (node.next.val, i, node.next))
        return dummy.next
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/T23.png)



### M148. 排序链表

https://leetcode.cn/problems/sort-list/


思路：

采用自底向上的归并排序。首先遍历链表得到长度 n，从 step = 1 开始，每次将链表切分为长度为 step 的两段有序子链表，再将它们合并并接到结果链表末尾。每轮结束后将 step 翻倍，直到整个链表有序。由于采用迭代方式，无需额外的递归栈空间。

预估耗时：



代码

```python
# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next
class Solution:
    def sortList(self, head: Optional[ListNode]) -> Optional[ListNode]:
        n, cur = 0, head
        while cur:
            n += 1
            cur = cur.next
        dummy = ListNode(0, head)
        step = 1
        while step < n:
            cur = dummy.next
            tail = dummy
            while cur:
                left = cur
                right = self.split(left, step)
                cur = self.split(right, step)
                tail = self.merge(left, right, tail)
            step *= 2
        return dummy.next

    def split(self, head, n):
        if not head: return None
        for _ in range(n - 1):
            if not head.next: break
            head = head.next
        second = head.next
        head.next = None
        return second

    def merge(self, left, right, tail):
        while left and right:
            if left.val <= right.val:
                tail.next = left
                left = left.next
            else:
                tail.next = right
                right = right.next
            tail = tail.next
        tail.next = left or right
        while tail.next: tail = tail.next
        return tail
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M148.png)



### M05442: 兔子与星空

MST, http://cs101.openjudge.cn/practice/05442/


思路：

采用 Kruskal 算法求最小生成树。首先将所有边按照权值从小到大排序，然后依次遍历每条边，利用并查集判断两个端点是否属于同一连通分量。若不属于，则合并两个集合并累加边权，避免形成环。当选取的边数达到 n - 1 时结束，输出最小生成树的总权值。

预估耗时：



代码

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w;
};

int parent[26];

int find(int x) {
    if (parent[x] != x)
        parent[x] = find(parent[x]);
    return parent[x];
}

int main() {
    int n;
    while (cin >> n && n != 0) {
        vector<Edge> edges;

        for (int i = 0; i < n; i++)
            parent[i] = i;

        for (int i = 0; i < n - 1; i++) {
            char u, v;
            int k, w;
            cin >> u >> k;

            while (k--) {
                cin >> v >> w;
                edges.push_back({u - 'A', v - 'A', w});
            }
        }

        sort(edges.begin(), edges.end(),
             [](const Edge& a, const Edge& b) {
                 return a.w < b.w;
             });

        int ans = 0, cnt = 0;

        for (auto [u, v, w] : edges) {
            int pu = find(u);
            int pv = find(v);

            if (pu != pv) {
                parent[pu] = pv;
                ans += w;
                cnt++;

                if (cnt == n - 1)
                    break;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M05442.png)



## 2. 学习总结和收获

<mark>如果作业题目简单，有否额外练习题目，比如：OJ“数算2026fall每日选做”、CF、LeetCode、洛谷等网站题目。</mark>

