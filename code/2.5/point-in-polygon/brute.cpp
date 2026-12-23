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
    int m;
    cin >> m;
    while (m--) {
        P q;
        cin >> q.x >> q.y;
        int r = classify(poly, q);
        cout << (r == 0 ? "OUTSIDE" : r == 1 ? "BOUNDARY" : "INSIDE") << "\n";
    }
}
