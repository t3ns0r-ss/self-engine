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
    int n = randInt(1, 7);
    set<pair<int, int>> s;
    while ((int)s.size() < n) s.insert({randInt(0, 3), randInt(0, 3)});
    vector<pair<int, int>> v(s.begin(), s.end());
    shuffle(v.begin(), v.end(), rng);  // any input order
    cout << n << "\n";
    for (auto& p : v) cout << p.first << " " << p.second << "\n";
}
