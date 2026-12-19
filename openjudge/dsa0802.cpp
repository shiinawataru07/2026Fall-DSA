#include<iostream>
#include<string>
#include<set>
using namespace std;
int ctoi[200];
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    ctoi['A'] = 2;
    ctoi['B'] = 2;
    ctoi['C'] = 2;
    ctoi['D'] = 3;
    ctoi['E'] = 3;
    ctoi['F'] = 3;
    ctoi['G'] = 4;
    ctoi['H'] = 4;
    ctoi['I'] = 4;
    ctoi['J'] = 5;
    ctoi['K'] = 5;
    ctoi['L'] = 5;
    ctoi['M'] = 6;
    ctoi['N'] = 6;
    ctoi['O'] = 6;
    ctoi['P'] = 7;
    ctoi['R'] = 7;
    ctoi['S'] = 7;
    ctoi['T'] = 8;
    ctoi['U'] = 8;
    ctoi['V'] = 8;
    ctoi['W'] = 9;
    ctoi['X'] = 9;
    ctoi['Y'] = 9;
    multiset<string> mst;
    int n; cin >> n;
    while (n--) {
        string s; cin >> s;
        string t = "";
        for (char c : s) {
            if (c == '-') continue;
            if (c >= '0' && c <= '9') t += c;
            else if (c >= 'a' && c <= 'z') t += ctoi[c - 'a' + 'A'] + '0';
            else t += ctoi[c] + '0';
        }
        mst.insert(t);
    }
    bool flg = true;
    for (auto it = mst.begin(); it != mst.end();) {
        if (mst.count(*it) > 1) {
            flg = false;
            cout << (*it).substr(0, 3) << '-' << (*it).substr(3, 4) << ' ' << mst.count(*it) << '\n';
        }
        it = mst.upper_bound(*it);
    }
    if (flg) cout << "No duplicates.\n";
}