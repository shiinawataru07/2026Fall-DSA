#include<iostream>
#include<vector>
using namespace std;

long long cnt;
void merge(vector<int>& arr, vector<int>& buf, int left, int mid, int right) {
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) buf[k++] = arr[i++];
        else {
            buf[k++] = arr[j++];
            cnt += mid - i + 1;
        }
    }
    while (i <= mid) buf[k++] = arr[i++];
    while (j <= right) buf[k++] = arr[j++];
    for (int i = left; i <= right; i++) arr[i] = buf[i];
}
void merge_sort(vector<int>& arr, vector<int>& buf, int left, int right) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    merge_sort(arr, buf, left, mid);
    merge_sort(arr, buf, mid + 1, right);
    merge(arr, buf, left, mid, right);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    while (cin >> n && n != 0) {
        cnt = 0;
        vector<int> arr(n);
        vector<int> buf(n);
        for (int i = 0; i < n; i++) cin >> arr[i];
        merge_sort(arr, buf, 0, n - 1);
        cout << cnt << "\n";
    }
}