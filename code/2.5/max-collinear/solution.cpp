#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

// snippet:begin
// The largest number of the (distinct) points that lie on one straight line.
int maxOnLine(const vector<P>& p) {
    int n = p.size(), best = min(n, 1);
    for (int i = 0; i < n; i++) {
        map<pair<long long, long long>, int> seen;  // direction from p[i] -> how many points
        for (int j = i + 1; j < n; j++) {
            long long dx = p[j].x - p[i].x, dy = p[j].y - p[i].y;
            long long g = gcd(dx, dy);
            dx /= g, dy /= g;
            if (dx < 0 || (dx == 0 && dy < 0)) dx = -dx, dy = -dy;
            best = max(best, ++seen[{dx, dy}] + 1);
        }
    }
    return best;
}
// snippet:end

int main() {
    int n;
    cin >> n;
    vector<P> poly(n);
    for (P& p : poly) cin >> p.x >> p.y;
    cout << maxOnLine(poly) << "\n";
}
