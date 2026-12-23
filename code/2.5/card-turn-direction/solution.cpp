#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };
long long cross(P a, P b, P c) { return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x); }
long long dist2(P a, P b) { return (b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y); }
void line(const string& id, long long brute, long long method) {
    cout << id << " brute=" << brute << " method=" << method << '\n';
}
// Brute force for segments: sample the first segment finely and test each sample against the second.
bool sampled(P a, P b, P c, P d) {
    for (long long k = 0; k <= 240; k++) {
        P q{a.x * (240 - k) + b.x * k, a.y * (240 - k) + b.y * k};
        P s{c.x * 240, c.y * 240}, e{d.x * 240, d.y * 240};
        if (cross(s, e, q) == 0 && min(s.x, e.x) <= q.x && q.x <= max(s.x, e.x) && min(s.y, e.y) <= q.y && q.y <= max(s.y, e.y)) return true;
    }
    return false;
}
int main() {
    // P1: are (0,0), (2,4), (3,6) on one line? Brute: equal slopes as fractions.
    line("P1", 4LL * 3 == 6LL * 2, cross({0, 0}, {2, 4}, {3, 6}) == 0);
    // P2: walking (0,0) -> (4,0) -> (4,3), is the turn to the left? Brute: the new point is above the x axis.
    line("P2", 3 > 0, cross({0, 0}, {4, 0}, {4, 3}) > 0);
    // N1: do the segments (0,0)-(2,0) and (3,0)-(5,0) share a point? Method: only collinearity.
    line("N1", sampled({0, 0}, {2, 0}, {3, 0}, {5, 0}), cross({0, 0}, {2, 0}, {3, 0}) == 0 && cross({0, 0}, {2, 0}, {5, 0}) == 0);
    // N2: do (2,1) and (-4,-2) point the same way? Method: zero cross product.
    bool same = false;
    for (int k = 1; k <= 10; k++) same |= 2 * k == -4 && 1 * k == -2;
    line("N2", same, cross({0, 0}, {2, 1}, {-4, -2}) == 0);
}
