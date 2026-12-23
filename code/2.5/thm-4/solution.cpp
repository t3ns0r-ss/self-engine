#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

// snippet:begin
// Theorem 2.5.4. Where is q relative to a simple polygon?
// Returns 0 outside, 1 on the boundary, 2 inside.
int locate(const vector<P>& poly, P q) {
    bool inside = false;
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        P a = poly[i], b = poly[(i + 1) % n];
        long long cross = (b.x - a.x) * (q.y - a.y) - (b.y - a.y) * (q.x - a.x);
        if (cross == 0 && min(a.x, b.x) <= q.x && q.x <= max(a.x, b.x) &&
            min(a.y, b.y) <= q.y && q.y <= max(a.y, b.y)) return 1;
        // The edge crosses the ray from q to the right: one end above q, the other not above.
        if ((a.y > q.y) != (b.y > q.y) && (cross > 0) == (b.y > a.y)) inside = !inside;
    }
    return inside ? 2 : 0;
}
// snippet:end

int main() {
    vector<P> notch = {{0, 0}, {6, 0}, {6, 4}, {3, 1}, {0, 4}};
    cout << locate(notch, {1, 1}) << ' ' << locate(notch, {3, 3}) << ' ' << locate(notch, {6, 2}) << '\n';
    cout << locate(notch, {-1, 4}) << ' ' << locate(notch, {-1, 1}) << '\n';
    // Check against the angle sum: a point off the boundary is inside iff the turning angle is a full circle.
    for (int x = -2; x <= 8; x++)
        for (int y = -2; y <= 6; y++) {
            int got = locate(notch, {x, y});
            if (got == 1) continue;
            double total = 0;
            for (size_t i = 0; i < notch.size(); i++) {
                P a = notch[i], b = notch[(i + 1) % notch.size()];
                double ax = a.x - x, ay = a.y - y, bx = b.x - x, by = b.y - y;
                total += atan2(ax * by - ay * bx, ax * bx + ay * by);
            }
            if ((fabs(total) > 3) != (got == 2)) return 1;
        }
}
