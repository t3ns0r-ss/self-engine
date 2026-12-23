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
    auto shoelace = [](vector<P> v) {
        long long s = 0;
        for (size_t i = 0; i < v.size(); i++) s += v[i].x * v[(i + 1) % v.size()].y - v[i].y * v[(i + 1) % v.size()].x;
        return llabs(s);
    };
    // Unit cells covered, counted through their centres (coordinates doubled).
    auto cells = [](function<bool(int, int)> in) {
        long long n = 0;
        for (int x = 1; x < 20; x += 2)
            for (int y = 1; y < 20; y += 2) n += in(x, y);
        return n;
    };
    // P1: twice the area of the triangle (0,0), (4,0), (4,3). Brute: base times height.
    line("P1", 4 * 3, shoelace({{0, 0}, {4, 0}, {4, 3}}));
    // P2: integer points strictly inside the square with corners (0,0) and (3,3). Method: Pick.
    long long inside = 0;
    for (int x = 1; x < 3; x++)
        for (int y = 1; y < 3; y++) inside++;
    line("P2", inside, (shoelace({{0, 0}, {3, 0}, {3, 3}, {0, 3}}) - 12 + 2) / 2);
    // N1: twice the area of the self-crossing "bowtie" (0,0), (2,2), (2,0), (0,2): two triangles of area 1.
    line("N1", 2 * (1 + 1), shoelace({{0, 0}, {2, 2}, {2, 0}, {0, 2}}));
    // N2: the area of the union of the squares [0,2]^2 and [1,3]^2. Method: add the two shoelace areas.
    long long un = cells([](int x, int y) { return (x < 4 && y < 4) || (x > 2 && x < 6 && y > 2 && y < 6); });
    line("N2", un, (shoelace({{0, 0}, {2, 0}, {2, 2}, {0, 2}}) + shoelace({{1, 1}, {3, 1}, {3, 3}, {1, 3}})) / 2);
}
