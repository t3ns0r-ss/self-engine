#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

// snippet:begin
// Theorem 2.5.3. Do the closed segments ab and cd share at least one point?
int side(P a, P b, P c) {
    long long cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    return (cross > 0) - (cross < 0);
}
// c is known to be on the line ab: is it between a and b?
bool within(P a, P b, P c) {
    return min(a.x, b.x) <= c.x && c.x <= max(a.x, b.x) && min(a.y, b.y) <= c.y && c.y <= max(a.y, b.y);
}
bool meet(P a, P b, P c, P d) {
    int s1 = side(a, b, c), s2 = side(a, b, d), s3 = side(c, d, a), s4 = side(c, d, b);
    if (s1 * s2 < 0 && s3 * s4 < 0) return true;
    return (s1 == 0 && within(a, b, c)) || (s2 == 0 && within(a, b, d)) ||
           (s3 == 0 && within(c, d, a)) || (s4 == 0 && within(c, d, b));
}
// snippet:end

int main() {
    cout << meet({0, 0}, {4, 4}, {0, 4}, {4, 0}) << ' ' << meet({0, 0}, {4, 0}, {2, 0}, {2, 3}) << '\n';
    cout << meet({0, 0}, {2, 0}, {3, 0}, {5, 0}) << ' ' << meet({0, 0}, {4, 4}, {3, 0}, {4, 1}) << '\n';
    // Check: solve a + t(b - a) = c + u(d - c) with fractions on every pair of segments of a 3 x 3 grid.
    vector<P> g;
    for (int x = 0; x < 3; x++)
        for (int y = 0; y < 3; y++) g.push_back({x, y});
    for (P a : g) for (P b : g) for (P c : g) for (P d : g) {
        if ((a.x == b.x && a.y == b.y) || (c.x == d.x && c.y == d.y)) continue;
        bool want = false;
        // Coordinates are at most 2, so a common point exists iff one of these sample points of ab lies on cd.
        for (int k = 0; k <= 24; k++) {
            P q{a.x * (24 - k) + b.x * k, a.y * (24 - k) + b.y * k};
            P cs{c.x * 24, c.y * 24}, ds{d.x * 24, d.y * 24};
            if (side(cs, ds, q) == 0 && within(cs, ds, q)) want = true;
        }
        if (meet(a, b, c, d) != want) return 1;
    }
}
