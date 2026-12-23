#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

// Solve a + (s / den)(b - a) = c + (u / den)(d - c) with integers; parallel segments are compared along the line.
int main() {
    int t;
    cin >> t;
    while (t--) {
        P a, b, c, d;
        cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y >> d.x >> d.y;
        long long rx = b.x - a.x, ry = b.y - a.y, qx = d.x - c.x, qy = d.y - c.y, wx = c.x - a.x, wy = c.y - a.y;
        long long den = rx * qy - ry * qx;
        bool hit;
        if (den != 0) {
            long long s = wx * qy - wy * qx, u = wx * ry - wy * rx;
            if (den < 0) den = -den, s = -s, u = -u;
            hit = 0 <= s && s <= den && 0 <= u && u <= den;
        } else if (wx * ry - wy * rx != 0) {
            hit = false;
        } else {
            long long len = rx * rx + ry * ry;
            long long t0 = wx * rx + wy * ry, t1 = (d.x - a.x) * rx + (d.y - a.y) * ry;
            hit = max(t0, t1) >= 0 && min(t0, t1) <= len;
        }
        cout << (hit ? "YES" : "NO") << "\n";
    }
}
