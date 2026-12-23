#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

int classify(const vector<P>& poly, P q) {
    int n = poly.size();
    double total = 0;
    for (int i = 0; i < n; i++) {
        P a = poly[i], b = poly[(i + 1) % n];
        long long ax = a.x - q.x, ay = a.y - q.y, bx = b.x - q.x, by = b.y - q.y;
        long long cr = ax * by - ay * bx, dt = ax * bx + ay * by;
        if (cr == 0 && dt <= 0) return 1;
        total += atan2((double)cr, (double)dt);
    }
    return fabs(total) > 3 ? 2 : 0;
}

int main() {
    int n;
    cin >> n;
    vector<P> poly(n);
    for (P& p : poly) cin >> p.x >> p.y;
    long long in = 0, on = 0;
    long long lx = LLONG_MAX, hx = LLONG_MIN, ly = LLONG_MAX, hy = LLONG_MIN;
    for (P p : poly) lx = min(lx, p.x), hx = max(hx, p.x), ly = min(ly, p.y), hy = max(hy, p.y);
    for (long long x = lx; x <= hx; x++)
        for (long long y = ly; y <= hy; y++) {
            int r = classify(poly, {x, y});
            in += r == 2;
            on += r == 1;
        }
    cout << in << " " << on << "\n";
}
