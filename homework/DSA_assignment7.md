# DSA Assignment #7: 编程练习

*Updated: 2026-10-21 19:30 (GMT+8)*  
*完成学生：<mark>张然博，信息科学技术学院</mark>*



>**说明：**
>
>内容要求：每个题目包含：**解题思路**（可选）、**源代码**、**Accepted 截图**、**预估耗时**（可选）。
>



## 1. 题目

### M129.求根节点到叶节点数字之和

dfs, https://leetcode.cn/problems/sum-root-to-leaf-numbers/


思路：

根节点到叶节点的路径可以看作是一个数字，根节点的值是最高位，叶节点的值是最低位。我们把每次累加的动作都放到叶节点上，叶节点的值就是这个数字的值。我们可以在 DFS 的过程中，把当前节点的值乘以 10 传递给子节点。这样，当我们到达叶节点时，就得到了完整的数字。

预估耗时：

0ms


代码

```python
# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def sumNumbers(self, root: TreeNode | None) -> int:
        ans = 0
        def dfs(root):
            nonlocal ans
            if root == None: return
            if root.left == None and root.right == None:
                ans += root.val
                return
            if root.left:
                root.left.val += root.val * 10
                dfs(root.left)
            if root.right:
                root.right.val += root.val * 10
                dfs(root.right)
        dfs(root)
        return ans
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M129.png)



### M22158:根据二叉树前中序序列建树

tree, http://cs101.openjudge.cn/practice/22158/


思路：

前序遍历的第一个节点是根节点，在中序遍历中找到这个节点的位置，左边的节点是左子树，右边的节点是右子树。然后递归地对左右子树进行同样的操作。

预估耗时：

17ms

代码

```cpp
#include<iostream>
#include<string>
#include<vector>
using namespace std;
string build(string pre, string mid) {
    if (pre.empty()) return "";
    char root = pre[0];
    int pos = mid.find(root);
    string left = build(pre.substr(1, pos), mid.substr(0, pos));
    string right = build(pre.substr(pos + 1), mid.substr(pos + 1));
    return left + right + root;
}
int main() {
    string pre, mid;
    while (cin >> pre >> mid) {
        cout << build(pre, mid) << endl;
    }
}
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M22158.png)



### M24729:括号嵌套树

dfs, stack, http://cs101.openjudge.cn/practice/24729/


思路：

用一个栈来辅助进行遍历，前序遍历其实就是输入的顺序。而如果一个字符后面为左括号，说明有子节点，我们就把这个字符入栈，直到遇到右括号，说明当前节点的子树遍历完了，我们就把栈顶元素出栈。

预估耗时：

36ms

代码

```python
s = input().strip()
pre = []
post = []
stack = []
for i, c in enumerate(s):
    if c.isupper():
        pre.append(c)
        if i + 1 < len(s) and s[i + 1] == '(':
            stack.append(c)
        else:
            post.append(c)
    elif c == ')':
        post.append(stack.pop())
print(''.join(pre))
print(''.join(post))
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M24729.png)



### M01577: Falling Leaves

tree, http://cs101.openjudge.cn/practice/01577/


思路：

从最后一行开始，逆序恢复二叉搜索树。
根据二叉搜索树左小右大的性质，递归插入每个节点，使用指针的引用 Node*& 修改子树指针，并通过 depth 避免同一轮删除的节点互为祖先和后代。
建树完成后，进行前序遍历（根、左、右）并输出结果，最后释放树的内存，处理下一组数据。

预估耗时：

16ms

代码

```cpp
#include<iostream>
#include<string>
#include<vector>
using namespace std;
struct Node {
    char val;
    int depth = -1;
    Node* left = nullptr;
    Node* right = nullptr;
};
void preorder(Node* root) {
    if (root == nullptr) return;
    cout << root->val;
    preorder(root->left);
    preorder(root->right);
}
void add(Node*& root, Node* cur) {
    if (root == nullptr) {
        root = cur;
        return;
    }
    if (root->depth == cur->depth) return;
    if (cur->val < root->val) add(root->left, cur);
    else add(root->right, cur);
}
void destroy(Node* root) {
    if (root == nullptr) return;
    destroy(root->left);
    destroy(root->right);
    delete root;
}
int main() {
    vector<string> ss;
    string s;
    while (cin >> s) {
        if (s != "*" && s != "$") {
            ss.push_back(s);
            continue;
        }
        Node* root = new Node();
        root->val = ss.back()[0];
        for (int i = ss.size() - 2; i >= 0; i--) {
            for (char c : ss[i]) {
                Node* cur = new Node();
                cur->val = c;
                cur->depth = i;
                add(root, cur);
            }
        }
        preorder(root);
        cout << endl;
        destroy(root);
        if (s == "*") ss.clear();
        if (s == "$") break;
    }
}
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M01577.png)



### 1843D. Apple Tree

 Combinatorics, dfs and similar, dp, math, trees, 1200,  https://codeforces.com/problemset/problem/1843/D


思路：

使用深度优先搜索（DFS）遍历树，做树上 dp，计算每个节点的子树内叶子节点数量。最终答案即为每个查询中两个节点的子树叶子节点数量的乘积。

预估耗时：

328ms

代码

```cpp
#include<iostream>
#include<vector>
using namespace std;
int dp[200001];
void dfs(int u, int p, vector<vector<int>>& adj) {
    dp[u] = 0;
    for (int v : adj[u]) {
        if (v == p) continue;
        dfs(v, u, adj);
        dp[u] += dp[v];
    }
    if (dp[u] == 0) dp[u] = 1;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<vector<int>> adj(n + 1, vector<int>());
        for (int i = 0; i < n - 1; i++) {
            int u, v; cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        dfs(1, 0, adj);
        int q; cin >> q;
        while (q--) {
            int x, y; cin >> x >> y;
            cout << 1LL * dp[x] * dp[y] << "\n";
        }
    }
}
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/CF1843D.png)



### 04082: 树的镜面映射

http://cs101.openjudge.cn/practice/04082/


思路：

建树：根据输入的前序遍历序列，利用栈维护尚未填满子节点的内部节点，依次构建伪满二叉树。
获取子节点：利用左孩子右兄弟表示法，从当前节点的左孩子出发，沿右指针遍历其在原多叉树中的所有子节点，忽略虚节点 $。
镜面映射：将所有子节点依次压入辅助栈，再弹出并加入 BFS 队列，实现子节点的反序访问。
层序遍历：不断取出队首节点并输出，实现镜面映射后的宽度优先遍历，无须实际修改树的结构。

预估耗时：

17ms

代码

```cpp
#include<iostream>
#include<stack>
#include<string>
#include<queue>
using namespace std;
struct BiNode {
    BiNode* left = nullptr;
    BiNode* right = nullptr;
    char val;
};
void bfs(BiNode* root) {
    queue<BiNode*> q;
    q.push(root);
    bool first = true;
    while (!q.empty()) {
        BiNode* node = q.front(); q.pop();
        if (first) first = false;
        else cout << " ";
        cout << node->val;
        stack<BiNode*> st;
        BiNode* v = node->left;
        while (v && v->val != '$') {
            st.push(v);
            v = v->right;
        }
        while (!st.empty()) {
            q.push(st.top());
            st.pop();
        }
    }
    cout << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n; cin >> n;
    stack<BiNode*> st;
    BiNode* root = new BiNode();
    while (n--) {
        string s; cin >> s;
        if (st.empty()) {
            root->val = s[0];
            st.push(root);
            continue;
        }
        BiNode* node = new BiNode();
        node->val = s[0];
        if (st.top()->left == nullptr) st.top()->left = node;
        else {
            st.top()->right = node;
            st.pop();
        }
        if (s[1] == '0') st.push(node);
    }
    bfs(root);
}
```



代码运行截图 <mark>（至少包含有"Accepted"）</mark>

![img](imgs/M04082.png)



## 2. 学习总结和收获

<mark>如果作业题目简单，有否额外练习题目，比如：OJ“数算2026fall每日选做”、CF、LeetCode、洛谷等网站题目。</mark>

