#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

// Twice the area of a simple polygon whose vertices are listed along the boundary.
long long twiceArea(const vector<P>& poly) {
    __int128 sum = 0;
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        P a = poly[i], b = poly[(i + 1) % n];
        sum += (__int128)a.x * b.y - (__int128)a.y * b.x;
    }
    return (long long)(sum < 0 ? -sum : sum);
}

// snippet:begin
// Lattice points on the boundary: each edge adds gcd(|dx|, |dy|).
long long boundaryPoints(const vector<P>& poly) {
    long long total = 0;
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        P a = poly[i], b = poly[(i + 1) % n];
        total += gcd(llabs(b.x - a.x), llabs(b.y - a.y));
    }
    return total;
}
// Pick's theorem solved for the interior points; area2 is twice the area.
long long interiorPoints(long long area2, long long boundary) { return (area2 - boundary + 2) / 2; }
// snippet:end

int main() {
    int n;
    cin >> n;
    vector<P> poly(n);
    for (P& p : poly) cin >> p.x >> p.y;
    long long on = boundaryPoints(poly);
    cout << interiorPoints(twiceArea(poly), on) << " " << on << "\n";
}
