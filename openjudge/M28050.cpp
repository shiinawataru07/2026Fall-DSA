#include<iostream>
#include<vector>
#include<algorithm>
#include<tuple>
using namespace std;

int n;
int sx, sy;
bool visited[20][20];
int dx[8] = {1, 2, 2, 1, -1, -2, -2, -1};
int dy[8] = {2, 1, -1, -2, -2, -1, 1, 2};
bool valid(int x, int y) { return x >= 0 && x < n && y >= 0 && y < n; }
int degree(int x, int y) {
    int cnt = 0;
    for (int dir = 0; dir < 8; dir++) {
        int nx = x + dx[dir];
        int ny = y + dy[dir];
        if (valid(nx, ny) && !visited[nx][ny])
            cnt++;
    }
    return cnt;
}
bool dfs(int x, int y, int step) {
    if (step == n * n - 1) return true;
    vector<tuple<int, int, int>> candidates;
    for (int dir = 0; dir < 8; dir++) {
        int nx = x + dx[dir];
        int ny = y + dy[dir];
        if (valid(nx, ny) && !visited[nx][ny]) {
            int cnt = degree(nx, ny);
            if (cnt == 0 && step != n * n - 2) return false;
            int a = 2 * nx - n + 1;
            int b = 2 * ny - n + 1;
            int dist = a * a + b * b;
            candidates.push_back({cnt, -dist, dir});
        }
    }
    sort(candidates.begin(), candidates.end());
    for (auto p : candidates) {
        int dir = get<2>(p);
        int nx = x + dx[dir];
        int ny = y + dy[dir];
        visited[nx][ny] = true;
        if (dfs(nx, ny, step + 1)) return true;
        visited[nx][ny] = false;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> sx >> sy;
    if (n < 5 || (n % 2 == 1 && (sx + sy) % 2 == 1)) {
        cout << "fail";
        return 0;
    }
    visited[sx][sy] = true;
    if (dfs(sx, sy, 0)) cout << "success";
    else cout << "fail";
}