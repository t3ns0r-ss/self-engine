#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

int main() {
    int n;
    cin >> n;
    vector<P> poly(n);
    for (P& p : poly) cin >> p.x >> p.y;
    int best = min(n, 2);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            int c = 0;
            for (int k = 0; k < n; k++)
                c += (poly[j].x - poly[i].x) * (poly[k].y - poly[i].y) == (poly[j].y - poly[i].y) * (poly[k].x - poly[i].x);
            best = max(best, c);
        }
    cout << best << "\n";
}
