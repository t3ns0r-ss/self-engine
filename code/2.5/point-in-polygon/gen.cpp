#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    if (argc < 2) {
        cerr << "usage: gen <seed>\n";
        return 1;
    }
    mt19937 rng(atoi(argv[1]));
    auto randInt = [&](int lo, int hi) {
        return (int)(rng() % (unsigned)(hi - lo + 1)) + lo;
    };
    auto side = [](pair<int, int> a, pair<int, int> b, pair<int, int> c) {
        int v = (b.first - a.first) * (c.second - a.second) - (b.second - a.second) * (c.first - a.first);
        return (v > 0) - (v < 0);
    };
    auto on = [&](pair<int, int> a, pair<int, int> b, pair<int, int> c) {
        return side(a, b, c) == 0 && min(a.first, b.first) <= c.first && c.first <= max(a.first, b.first) &&
               min(a.second, b.second) <= c.second && c.second <= max(a.second, b.second);
    };
    vector<pair<int, int>> v;
    while (true) {
        int n = randInt(3, 6);
        v.clear();
        for (int i = 0; i < n; i++) v.push_back({randInt(0, 5), randInt(0, 5)});
        bool ok = true;
        for (int i = 0; i < n && ok; i++) {
            auto a = v[i], b = v[(i + 1) % n];
            if (a == b) ok = false;
            for (int j = 0; j < n && ok; j++) {
                if (j == i) continue;
                auto c = v[j], d = v[(j + 1) % n];
                if (j == (i + 1) % n) {
                    if (on(a, b, d) || on(c, d, a)) ok = false;
                } else if ((i == (j + 1) % n)) {
                    continue;
                } else if ((side(a, b, c) * side(a, b, d) < 0 && side(c, d, a) * side(c, d, b) < 0) ||
                           on(a, b, c) || on(a, b, d) || on(c, d, a) || on(c, d, b)) {
                    ok = false;
                }
            }
        }
        if (ok) break;
    }
    cout << v.size() << "\n";
    for (auto& p : v) cout << p.first << " " << p.second << "\n";
    cout << 8 << "\n";
    for (int i = 0; i < 8; i++) cout << randInt(-1, 6) << " " << randInt(-1, 6) << "\n";
}
