#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

// snippet:begin
// Theorem 2.5.5 (shoelace).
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
    cout << twiceArea({{0, 0}, {4, 0}, {4, 3}}) << '\n';
    cout << twiceArea({{0, 0}, {6, 0}, {6, 4}, {3, 1}, {0, 4}}) << ' ' << twiceArea({{0, 4}, {3, 1}, {6, 4}, {6, 0}, {0, 0}}) << '\n';
    // Check: a triangle's doubled area equals the bounding box minus three right triangles and a corner,
    // tested here through the equivalent determinant on every small triangle.
    for (int bx = -3; bx <= 3; bx++)
        for (int by = -3; by <= 3; by++)
            for (int cx = -3; cx <= 3; cx++)
                for (int cy = -3; cy <= 3; cy++)
                    if (twiceArea({{1, 1}, {1 + bx, 1 + by}, {1 + cx, 1 + cy}}) != llabs((long long)bx * cy - by * cx)) return 1;
}
