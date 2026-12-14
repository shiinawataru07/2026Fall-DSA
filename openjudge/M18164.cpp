#include<iostream>
#include<vector>
#include<queue>
using namespace std;
int main() {
    priority_queue<int, vector<int>, greater<int>> pq;
    int n; cin >> n;
    long long sum = 0;
    while (n--) {
        int x; cin >> x;
        pq.push(x);
    }
    while (pq.size() > 1) {
        int a = pq.top(); pq.pop();
        int b = pq.top(); pq.pop();
        sum += a + b;
        pq.push(a + b);
    }
    cout << sum << endl;
}