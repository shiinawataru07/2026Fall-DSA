#include<iostream>
#include<string>
#include<algorithm>
using namespace std;
int main() {
    string s, sub;
    while (cin >> s >> sub) {
        int idx = max_element(s.begin(), s.end()) - s.begin();
        cout << s.substr(0, idx + 1) << sub << s.substr(idx + 1) << endl;
    }
}