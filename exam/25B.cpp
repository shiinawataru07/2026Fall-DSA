#include<iostream>
using namespace std;

int parent[200005];
int cnt[200005];
long long ans;
int find(int x) {
    if (parent[x] != x) parent[x] = find(parent[x]);
    return parent[x];
}
void dsu(int x, int y) {
    int px = find(x);
    int py = find(y);
    if (px == py) return;
    parent[py] = px;
    ans += 1LL * cnt[px] * cnt[py];
    cnt[px] += cnt[py];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; int q; cin >> n >> q;
    for (int i = 1; i <= n; i++) {
        parent[i] = i;
        cnt[i] = 1;
    }
    while (q--) {
        int u, v; cin >> u >> v;
        dsu(u, v);
        cout << ans << '\n';
    }
}