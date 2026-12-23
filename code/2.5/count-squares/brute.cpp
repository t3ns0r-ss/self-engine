#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

int main() {
    int n;
    cin >> n;
    vector<P> poly(n);
    for (P& p : poly) cin >> p.x >> p.y;
    long long found = 0;
    for (int a = 0; a < n; a++)
        for (int b = a + 1; b < n; b++)
            for (int c = b + 1; c < n; c++)
                for (int d = c + 1; d < n; d++) {
                    int id[4] = {a, b, c, d};
                    vector<long long> len;
                    for (int i = 0; i < 4; i++)
                        for (int j = i + 1; j < 4; j++) {
                            long long x = poly[id[i]].x - poly[id[j]].x, y = poly[id[i]].y - poly[id[j]].y;
                            len.push_back(x * x + y * y);
                        }
                    sort(len.begin(), len.end());
                    found += len[0] == len[3] && len[4] == len[5] && len[4] == 2 * len[0];
                }
    cout << found << "\n";
}
