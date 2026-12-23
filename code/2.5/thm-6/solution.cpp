#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };
// Twice the area of a simple polygon whose vertices are listed along the boundary.
long long twiceArea(const vector<P>& poly) {
    __int128 sum = 0;
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        P a = poly[i], b = poly[(i + 1) % n];
        sum += (__int128)a.x * b.y - (__int128)a.y * b.x;
    }
    return (long long)(sum < 0 ? -sum : sum);
}

// snippet:begin
// Theorem 2.5.6 (Pick).
// Lattice points on the boundary: each edge adds gcd(|dx|, |dy|).
long long boundaryPoints(const vector<P>& poly) {
    long long total = 0;
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        P a = poly[i], b = poly[(i + 1) % n];
        total += gcd(llabs(b.x - a.x), llabs(b.y - a.y));
    }
    return total;
}
// Pick's theorem solved for the interior points; area2 is twice the area.
long long interiorPoints(long long area2, long long boundary) { return (area2 - boundary + 2) / 2; }
// snippet:end

int main() {
    vector<P> tri = {{0, 0}, {4, 0}, {4, 2}};
    cout << boundaryPoints(tri) << ' ' << interiorPoints(twiceArea(tri), boundaryPoints(tri)) << '\n';
    vector<P> sq = {{0, 0}, {3, 0}, {3, 3}, {0, 3}};
    cout << boundaryPoints(sq) << ' ' << interiorPoints(twiceArea(sq), boundaryPoints(sq)) << '\n';
    // Check: count the points of every small triangle one by one.
    for (int bx = -4; bx <= 4; bx++)
        for (int by = -4; by <= 4; by++)
            for (int cx = -4; cx <= 4; cx++)
                for (int cy = -4; cy <= 4; cy++) {
                    vector<P> t = {{0, 0}, {bx, by}, {cx, cy}};
                    long long det = bx * cy - by * cx;
                    if (det == 0) continue;
                    long long in = 0, on = 0;
                    for (int x = -4; x <= 4; x++)
                        for (int y = -4; y <= 4; y++) {
                            bool neg = false, pos = false, zero = false;
                            for (int i = 0; i < 3; i++) {
                                P a = t[i], b = t[(i + 1) % 3];
                                long long c = (b.x - a.x) * (y - a.y) - (b.y - a.y) * (x - a.x);
                                neg |= c < 0, pos |= c > 0, zero |= c == 0;
                            }
                            if (neg && pos) continue;
                            (zero ? on : in)++;
                        }
                    if (on != boundaryPoints(t) || in != interiorPoints(twiceArea(t), on)) return 1;
                }
}
