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