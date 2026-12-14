#include<iostream>
#include<vector>
using namespace std;
int cnt = 0;
void down(vector<int>& arr, int i, int n) {
    int j = i * 2;
    if (j > n) return;
    if (j + 1 <= n && arr[j + 1] < arr[j]) j++;
    if (arr[j] < arr[i]) {
        swap(arr[i], arr[j]);
        cnt++;
        down(arr, j, n);
    }
}
int main() {
    int n; cin >> n;
    vector<int> arr(n + 1);
    for (int i = 1; i <= n; ++i) cin >> arr[i];
    for (int i = n / 2; i >= 1; --i) {
        down(arr, i, n);
    }
    cout << cnt << endl;
}