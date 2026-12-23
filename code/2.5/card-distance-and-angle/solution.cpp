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
    auto dot = [](P a, P b, P c) { return (b.x - a.x) * (c.x - a.x) + (b.y - a.y) * (c.y - a.y); };
    // P1: is (0,0), (3,0), (0,4) right-angled? Brute: Pythagoras on the three squared sides.
    vector<long long> d = {dist2({0, 0}, {3, 0}), dist2({0, 0}, {0, 4}), dist2({3, 0}, {0, 4})};
    sort(d.begin(), d.end());
    P a{0, 0}, b{3, 0}, c{0, 4};
    line("P1", d[0] + d[1] == d[2], dot(a, b, c) == 0 || dot(b, a, c) == 0 || dot(c, a, b) == 0);
    // P2: are (3,4) and (5,0) equally far from the origin?
    line("P2", fabs(hypot(3, 4) - hypot(5, 0)) < 1e-9, dist2({0, 0}, {3, 4}) == dist2({0, 0}, {5, 0}));
    // N1: is going (0,0) -> (2,0) -> (4,0) shorter than going straight? Method: add squared lengths.
    line("N1", hypot(2, 0) + hypot(2, 0) < hypot(4, 0) - 1e-9, dist2({0, 0}, {2, 0}) + dist2({2, 0}, {4, 0}) < dist2({0, 0}, {4, 0}));
    // N2: are (0,0), (1,0), (1,1) on one line? Method: the two steps have equal length.
    line("N2", cross({0, 0}, {1, 0}, {1, 1}) == 0, dist2({0, 0}, {1, 0}) == dist2({1, 0}, {1, 1}));
}
