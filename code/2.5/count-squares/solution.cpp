#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

// snippet:begin
// Squares (any tilt) whose four corners are among the distinct points.
long long countSquares(const vector<P>& p) {
    set<pair<long long, long long>> have;
    for (P a : p) have.insert({a.x, a.y});
    long long found = 0;
    for (P a : p)
        for (P b : p) {
            if (a.x == b.x && a.y == b.y) continue;
            long long dx = b.x - a.x, dy = b.y - a.y;
            // Turn the side ab by 90 degrees: (dx, dy) becomes (-dy, dx).
            if (have.count({b.x - dy, b.y + dx}) && have.count({a.x - dy, a.y + dx})) found++;
        }
    return found / 4;  // each square is found once per side
}
// snippet:end

int main() {
    int n;
    cin >> n;
    vector<P> poly(n);
    for (P& p : poly) cin >> p.x >> p.y;
    cout << countSquares(poly) << "\n";
}
