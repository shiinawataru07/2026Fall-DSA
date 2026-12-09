#include<iostream>
#include<string>
#include<vector>
using namespace std;
string build(string pre, string mid) {
    if (pre.empty()) return "";
    char root = pre[0];
    int pos = mid.find(root);
    string left = build(pre.substr(1, pos), mid.substr(0, pos));
    string right = build(pre.substr(pos + 1), mid.substr(pos + 1));
    return left + right + root;
}
int main() {
    string pre, mid;
    while (cin >> pre >> mid) {
        cout << build(pre, mid) << endl;
    }
}