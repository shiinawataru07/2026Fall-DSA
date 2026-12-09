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