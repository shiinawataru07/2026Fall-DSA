#include<iostream>
#include<vector>
#include<string>
#include<queue>
using namespace std;

int n;
bool valid(int x, int y) { return x >= 0 && x < n && y >= 0 && y < n; }
int dx[4] = {0, 0, 1, -1};
int dy[4] = {1, -1, 0, 0};

int main() {
    cin >> n;
    vector<vector<int>> island(n, vector<int>(n));
    vector<vector<bool>> visited(n, vector<bool>(n, false));
    int sx, sy;
    for (int i = 0; i < n; ++i) {
        string str; cin >> str;
        for (int j = 0; j < n; ++j) {
            island[i][j] = str[j] - '0';
            if (island[i][j] == 1) {
                sx = i; sy = j;
            }
        }
    }
    int k = 0;
    queue<pair<int, int>> q;
    queue<pair<int, int>> q2;
    q.push({sx, sy});
    visited[sx][sy] = true;
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        for (int dir = 0; dir < 4; ++dir) {
            int nx = x + dx[dir], ny = y + dy[dir];
            if (valid(nx, ny) && island[nx][ny] == 0) {
                q2.push({x, y});
                break;
            }
        }
        for (int dir = 0; dir < 4; ++dir) {
            int nx = x + dx[dir], ny = y + dy[dir];
            if (valid(nx, ny) && !visited[nx][ny] && island[nx][ny] == 1) {
                visited[nx][ny] = true;
                q.push({nx, ny});
            }
        }
    }
    while (!q2.empty()) {
        int sz = q2.size();
        while (sz--) {
            auto [x, y] = q2.front(); q2.pop();
            for (int dir = 0; dir < 4; ++dir) {
                int nx = x + dx[dir], ny = y + dy[dir];
                if (valid(nx, ny) && !visited[nx][ny]) {
                    if (island[nx][ny] == 1) {
                        cout << k << endl;
                        return 0;
                    }
                    visited[nx][ny] = true;
                    q2.push({nx, ny});
                }
            }
        }
        k++;
    }
}