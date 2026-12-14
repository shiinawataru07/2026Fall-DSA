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