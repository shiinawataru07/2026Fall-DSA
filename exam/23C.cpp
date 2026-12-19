#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
int main () {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n; cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) {
        int tmp; cin >> tmp;
        a[i] -= tmp;
    }
    sort(a.begin(), a.end());
    long long ans = 0;
    for (int i = 0; i < n; i++) {
        int idx = upper_bound(a.begin(), a.end(), -a[i]) - a.begin();
        if (idx <= i) idx = i + 1;
        ans += n - idx;
    }
    cout << ans;
}