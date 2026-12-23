#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

// snippet:begin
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
// snippet:end

int main() {
    int n;
    cin >> n;
    vector<P> poly(n);
    for (P& p : poly) cin >> p.x >> p.y;
    cout << twiceArea(poly) << "\n";
}
