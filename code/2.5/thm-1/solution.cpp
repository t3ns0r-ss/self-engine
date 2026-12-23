#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

// snippet:begin
// Theorem 2.5.1. +1 if c is left of the line from a to b, -1 if right, 0 if on the line.
int orientation(P a, P b, P c) {
    long long cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    return (cross > 0) - (cross < 0);
}
// snippet:end

int main() {
    P a{0, 0}, b{4, 2};
    cout << orientation(a, b, {1, 3}) << ' ' << orientation(a, b, {3, 0}) << ' ' << orientation(a, b, {2, 1}) << '\n';
    cout << orientation(a, b, {6, 3}) << '\n';
    // Check: on small integer points the sign agrees with comparing slopes (b strictly to the right of a).
    for (int bx = 1; bx <= 3; bx++)
        for (int by = -3; by <= 3; by++)
            for (int cx = -3; cx <= 3; cx++)
                for (int cy = -3; cy <= 3; cy++) {
                    double lineY = (double)by * cx / bx;
                    int want = cy > lineY + 1e-9 ? 1 : cy < lineY - 1e-9 ? -1 : 0;
                    if (orientation({0, 0}, {bx, by}, {cx, cy}) != want) return 1;
                }
}
