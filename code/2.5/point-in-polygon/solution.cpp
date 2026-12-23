#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

// snippet:begin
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
    int n;
    cin >> n;
    vector<P> poly(n);
    for (P& p : poly) cin >> p.x >> p.y;
    int m;
    cin >> m;
    while (m--) {
        P q;
        cin >> q.x >> q.y;
        int r = locate(poly, q);
        cout << (r == 0 ? "OUTSIDE" : r == 1 ? "BOUNDARY" : "INSIDE") << "\n";
    }
}
