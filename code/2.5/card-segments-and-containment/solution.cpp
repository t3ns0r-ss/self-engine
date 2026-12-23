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
    // P1: do (0,0)-(4,4) and (0,4)-(4,0) share a point?
    P a{0, 0}, b{4, 4}, c{0, 4}, d{4, 0};
    line("P1", sampled(a, b, c, d), cross(a, b, c) * cross(a, b, d) < 0 && cross(c, d, a) * cross(c, d, b) < 0);
    // P2: is (2,2) inside the square (0,0), (4,0), (4,4), (0,4)? Method: left of all four edges.
    P s[4] = {{0, 0}, {4, 0}, {4, 4}, {0, 4}};
    bool left = true;
    for (int i = 0; i < 4; i++) left &= cross(s[i], s[(i + 1) % 4], {2, 2}) > 0;
    line("P2", 0 < 2 && 2 < 4, left);
    // N1: does the segment (0,0)-(4,0) meet the disc with centre (2,1) and radius 1? Method: test the two ends.
    bool brute = false;
    for (long long x = 0; x <= 400; x++) brute |= (x - 200) * (x - 200) + 100 * 100 <= 100 * 100;
    line("N1", brute, dist2({0, 0}, {2, 1}) <= 1 || dist2({4, 0}, {2, 1}) <= 1);
    // N2: do (0,0)-(1,1) and (0,1)-(1,0) share a point with integer coordinates? Method: do they meet at all?
    bool lattice = false;
    for (int x = 0; x <= 1; x++)
        for (int y = 0; y <= 1; y++) lattice |= x == y && x + y == 1;
    line("N2", lattice, sampled({0, 0}, {1, 1}, {0, 1}, {1, 0}));
}
