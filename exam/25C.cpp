#include<iostream>
#include<string>
#include<vector>
#include<algorithm>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int la, lb, k, q; cin >> la >> lb >> k >> q;
    string sa, sb; cin >> sa >> sb;
    vector<vector<int>> baned(26, vector<int>(26, 0));
    while (k--) {
        string c1, c2; cin >> c1 >> c2;
        baned[c1[0] - 'a'][c2[0] - 'a'] = 1;
    }
    vector<string> valid(26);
    for (int i = 0; i < 26; i++) {
        for (char c : sb) {
            if (!baned[i][c - 'a']) valid[i] += c;
        }
    }
    vector<long long> presum(la + 1, 0);
    for (int i = 1; i <= la; i++) {
        presum[i] = presum[i - 1] + valid[sa[i - 1] - 'a'].size();
    }
    while (q--) {
        long long x; cin >> x;
        long long p = x / 2;
        int idx = upper_bound(presum.begin(), presum.end(), p) - presum.begin() - 1;
        long long r = p - presum[idx];
        if (x % 2 == 0) cout << sa[idx] << '\n';
        else cout << valid[sa[idx] - 'a'][r] << '\n';
    }
}