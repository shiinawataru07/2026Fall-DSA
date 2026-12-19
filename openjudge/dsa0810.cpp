#include<iostream>
#include<vector>
#include<algorithm>
#include<iomanip>
#include<cmath>
using namespace std;
struct point {
    int x, y, z;
};
struct obj {
    point p1, p2;
    int dist;
};
bool cmp(const obj& a, const obj& b) {
    return a.dist > b.dist;
}
int main() {
    int n; cin >> n;
    vector<point> points(n);
    for (int i = 0; i < n; ++i) {
        cin >> points[i].x >> points[i].y >> points[i].z;
    }
    vector<obj> objs;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            obj o;
            o.p1 = points[i];
            o.p2 = points[j];
            o.dist = (o.p1.x - o.p2.x) * (o.p1.x - o.p2.x) + (o.p1.y - o.p2.y) * (o.p1.y - o.p2.y) + (o.p1.z - o.p2.z) * (o.p1.z - o.p2.z);
            objs.push_back(o);
        }
    }
    stable_sort(objs.begin(), objs.end(), cmp);
    for (const auto& o : objs) {
        cout << "(" << o.p1.x << "," << o.p1.y << "," << o.p1.z << ")-(" << o.p2.x << "," << o.p2.y << "," << o.p2.z << ")=" << fixed << setprecision(2) << sqrt(o.dist) << endl;
    }
}