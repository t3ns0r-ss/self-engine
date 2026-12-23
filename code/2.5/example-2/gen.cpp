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
    cout << 1 << "\n";
    for (int s = 0; s < 2; s++) {
        int a = randInt(0, 3), b = randInt(0, 3), c = a, d = b;
        while (c == a && d == b) c = randInt(0, 3), d = randInt(0, 3);
        cout << a << " " << b << " " << c << " " << d << " ";
    }
    cout << "\n";
}
