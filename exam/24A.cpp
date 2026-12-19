#include<iostream>
#include<vector>
using namespace std;

vector<int> pre;
void build(vector<int>& vec, int midl, int midr, int postl, int postr) {
    if (midl > midr) return;
    int root = vec[postr];
    pre.push_back(root);
    int k = midl;
    while (vec[k] != root) k++;
    int len = k - midl;
    build(vec, midl, k - 1, postl, postl + len - 1);
    build(vec, k + 1, midr, postl + len, postr - 1);
}

int main() {
    vector<int> vec;
    int x;
    while (cin >> x) vec.push_back(x);
    int n = vec.size() / 2;
    build(vec, 0, n - 1, n, vec.size() - 1);
    for (int i = 0; i < pre.size(); i++) {
        if (i) cout << " ";
        cout << pre[i];
    }
}