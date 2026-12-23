#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

// snippet:begin
// "LEFT", "RIGHT" or "TOUCH": where c is, looking from a towards b.
string position(P a, P b, P c) {
    long long cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (cross > 0) return "LEFT";
    if (cross < 0) return "RIGHT";
    return "TOUCH";
}
// snippet:end

int main() {
    int t;
    cin >> t;
    while (t--) {
        P a, b, c;
        cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y;
        cout << position(a, b, c) << "\n";
    }
}
