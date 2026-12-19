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