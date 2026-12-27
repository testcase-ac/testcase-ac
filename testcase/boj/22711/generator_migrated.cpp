#include <bits/stdc++.h>
using namespace std;

static std::mt19937_64 seedRng;

static void initSeed(int argc, char* argv[]) {
    unsigned long long seed = argc > 1
        ? std::strtoull(argv[1], nullptr, 10)
        : static_cast<unsigned long long>(std::chrono::steady_clock::now().time_since_epoch().count());
    seedRng.seed(seed);
    std::srand(static_cast<unsigned>(seed));
}

struct seeded_random_device {
    using result_type = unsigned long long;
    static constexpr result_type min() { return 0; }
    static constexpr result_type max() { return ~0ULL; }
    result_type operator()() { return seedRng(); }
};

#define random_device seeded_random_device

bool fitsInt64(int n) {
    long long d = 2LL * n;
    long long a0 = 0;
    while ((a0 + 1) * (a0 + 1) <= d) ++a0;
    if (a0 * a0 == d) return true;
    long long m = 0, c = 1, a = a0;
    long long p0 = 1, p1 = a0;
    long long q0 = 0, q1 = 1;
    while ((__int128)p1 * p1 - (__int128)d * q1 * q1 != 1) {
        m = c * a - m;
        c = (d - m * m) / c;
        a = (a0 + m) / c;
        if (p1 > (LLONG_MAX - p0) / a) return false;
        long long p2 = a * p1 + p0;
        long long q2 = a * q1 + q0;
        p0 = p1; p1 = p2;
        q0 = q1; q1 = q2;
    }
    return true;
}

int main(int argc, char* argv[]) {
    initSeed(argc, argv);
	random_device rd;
	mt19937_64 g(rd());
    vector<int> valid;
    for (int i = 1; i <= 10000; i++) {
        if (fitsInt64(i)) valid.push_back(i);
    }
    uniform_int_distribution<int> T(1,20), idx(0, (int)valid.size() - 1);
    int t=T(g);
    while(t--) cout<<valid[idx(g)]<<'\n';
    cout<<"0\n";
}
