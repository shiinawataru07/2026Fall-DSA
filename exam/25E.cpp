#include<iostream>
#include<map>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    map<long long, long long> cnt;
    int n; cin >> n;
    while (n--) {
        long long a, b; cin >> a >> b;
        cnt[a] += b;
    }
    long long ans = 0;
    while (cnt.size() > 1 || cnt.begin()->second > 1) {
        auto it = cnt.begin();
        long long a = it->first, b = it->second;
        cnt.erase(it);
        if (b / 2) {
            cnt[a * 2] += b / 2;
            ans += (b / 2) * a * 2;
        }
        if (b % 2) {
            it = cnt.begin();
            long long c = it->first;
            if (--it->second == 0) cnt.erase(it);
            cnt[a + c]++;
            ans += a + c;
        }
    }
    auto it = cnt.begin();
    cout << ans << endl;
}