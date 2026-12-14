#include<iostream>
#include<vector>
#include<string>
#include<algorithm>
using namespace std;

void dfs(int u, vector<vector<string>>& arr, vector<string>& ans) {
    while (!arr[u].empty()) {
        string s = arr[u].back();
        arr[u].pop_back();
        dfs(s.back() - 'a', arr, ans);
        ans.push_back(s);
    }
}

int main() {
    int casenum; cin >> casenum;
    while (casenum--) {
        int n; cin >> n;
        string start(21, 'z');
        vector<vector<string>> arr(26);
        vector<int> indeg(26, 0);
        for (int i = 0; i < n; i++) {
            string s; cin >> s;
            if (s < start) start = s;
            arr[s.front() - 'a'].push_back(s);
            indeg[s.back() - 'a']++;
            indeg[s.front() - 'a']--;
        }
        int pos = 0, neg = 0;
        int st = start.front() - 'a';
        bool valid = true;
        for (int i = 0; i < 26; i++) {
            if (indeg[i] == 1) pos++;
            else if (indeg[i] == -1) {
                neg++;
                st = i;
            }
            else if (indeg[i] != 0) valid = false;
        }
        if (!((pos == 1 && neg == 1) || (pos == 0 && neg == 0))) valid = false;
        if (!valid) {
            cout << "***" << endl;
            continue;
        }
        for (auto &v : arr) sort(v.rbegin(), v.rend());
        vector<string> ans;
        dfs(st, arr, ans);
        if (ans.size() != n) {
            cout << "***" << endl;
            continue;
        }
        reverse(ans.begin(), ans.end());
        for (int i = 0; i < ans.size(); i++) {
            if (i) cout << ".";
            cout << ans[i];
        }
        cout << endl;
    }
}