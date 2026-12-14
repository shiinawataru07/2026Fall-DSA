#include<iostream>
#include<vector>
using namespace std;
int main() {
    int n; cin >> n;
    vector<int> v(n + 1);
    for (int i = 1; i <= n; ++i) cin >> v[i];
    vector<int> dp(n + 1);
    for (int i = n; i >= 1; --i) {
        int c1 = v[i];
        for (int j = i * 4; j <= min(n, i * 4 + 3); ++j) c1 += dp[j];
        int c2 = 0;
        for (int j = i * 2; j <= min(n, i * 2 + 1); ++j) c2 += dp[j];
        dp[i] = max(c1, c2);
    }
    cout << dp[1] << endl;
}