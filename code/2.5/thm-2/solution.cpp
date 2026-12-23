#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

// snippet:begin
// Theorem 2.5.2. Dot product of the sides from a to b and from a to c: 0 means a right angle at a.
long long dot(P a, P b, P c) {
    return (b.x - a.x) * (c.x - a.x) + (b.y - a.y) * (c.y - a.y);
}
// Squared length of the segment ab: compare these instead of lengths.
long long dist2(P a, P b) { return dot(a, b, b); }
// snippet:end

int main() {
    cout << dot({0, 0}, {3, 0}, {0, 4}) << ' ' << dist2({3, 0}, {0, 4}) << '\n';
    cout << dot({0, 0}, {2, 1}, {-4, -2}) << ' ' << dist2({0, 0}, {3, 4}) << ' ' << dist2({0, 0}, {5, 0}) << '\n';
    // Check: Pythagoras, |bc|^2 = |ab|^2 + |ac|^2 - 2 dot.
    for (int bx = -3; bx <= 3; bx++)
        for (int by = -3; by <= 3; by++)
            for (int cx = -3; cx <= 3; cx++)
                for (int cy = -3; cy <= 3; cy++) {
                    P a{0, 0}, b{bx, by}, c{cx, cy};
                    if (dist2(b, c) != dist2(a, b) + dist2(a, c) - 2 * dot(a, b, c)) return 1;
                }
}
