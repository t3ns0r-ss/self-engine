#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

int main() {
    int n;
    cin >> n;
    vector<P> poly(n);
    for (P& p : poly) cin >> p.x >> p.y;
    // Trapezoid form: a different sum with the same value.
    long long sum = 0;
    for (int i = 0; i < n; i++) sum += (poly[(i + 1) % n].x - poly[i].x) * (poly[(i + 1) % n].y + poly[i].y);
    cout << llabs(sum) << "\n";
}
