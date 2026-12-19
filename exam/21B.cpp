#include<iostream>
#include<vector>
#include<string>
#include<cmath>
#include<unordered_set>
using namespace std;
int main() {
    vector<string> dict;
    unordered_set<string> ust;
    string s;
    while (cin >> s && s != "#") {
        dict.push_back(s);
        ust.insert(s);
    }
    while (cin >> s && s != "#") {
        if (ust.count(s)) {
            cout << s << " is correct" << endl;
            continue;
        }
        cout << s << ":";
        for (auto it = dict.begin(); it != dict.end(); it++) {
            string t = *it;
            if (abs((int)s.size() - (int)t.size()) > 1) continue;
            int diff = 0, i = 0, j = 0;
            while (i < s.size() && j < t.size()) {
                if (s[i] == t[j]) {
                    i++;
                    j++;
                }
                else {
                    if (++diff > 1) break;
                    if (s.size() > t.size()) i++;
                    else if (s.size() < t.size()) j++;
                    else {
                        i++;
                        j++;
                    }
                }
            }
            diff += (s.size() - i) + (t.size() - j);
            if (diff == 1) cout << " " << t; 
        }
        cout << endl;
    }
}