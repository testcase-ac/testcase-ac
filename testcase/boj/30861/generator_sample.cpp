#include "testlib.h"
#include <algorithm>
#include <string>
using namespace std;

using u128 = unsigned __int128;

static string toString128(u128 v) {
    if (v == 0) return "0";
    string s;
    while (v > 0) {
        s.push_back(static_cast<char>('0' + static_cast<int>(v % 10)));
        v /= 10;
    }
    reverse(s.begin(), s.end());
    return s;
}

static u128 randomByDigits(int digits) {
    if (digits == 21) {
        u128 res = 1;
        for (int i = 0; i < 20; ++i) res *= 10;
        return res;
    }
    u128 res = static_cast<u128>(rnd.next(1, 9));
    for (int i = 1; i < digits; ++i) {
        res = res * 10 + static_cast<u128>(rnd.next(0, 9));
    }
    return res;
}

static long long randomSmoothK(long long maxK) {
    const int primes[] = {2, 3, 5, 7};
    long long k = 1;
    int steps = rnd.next(0, 25);
    for (int i = 0; i < steps; ++i) {
        int p = primes[rnd.next(0, 3)];
        if (k <= maxK / p) {
            k *= p;
        }
    }
    return k;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    const long long MAX_K = 100000000000000000LL;
    u128 MAX_R = 1;
    for (int i = 0; i < 20; ++i) MAX_R *= 10;

    int mode = rnd.next(0, 3);
    long long k = 1;
    u128 L = 1, R = 1;

    if (mode == 0) {
        k = rnd.next(0, 1) ? randomSmoothK(100) : rnd.next(1LL, 100LL);
        long long a = rnd.next(1LL, 300LL);
        long long b = rnd.next(1LL, 300LL);
        if (a > b) swap(a, b);
        L = static_cast<u128>(a);
        R = static_cast<u128>(b);
    } else if (mode == 1) {
        k = randomSmoothK(1000000000LL);
        int d1 = rnd.next(1, 10);
        int d2 = rnd.next(1, 10);
        L = randomByDigits(d1);
        R = randomByDigits(d2);
        if (L > R) swap(L, R);
    } else if (mode == 2) {
        k = rnd.next(0, 2) ? randomSmoothK(MAX_K) : rnd.next(1LL, MAX_K);
        int d1 = rnd.next(1, 21);
        int d2 = rnd.next(1, 21);
        L = randomByDigits(d1);
        R = randomByDigits(d2);
        if (L > R) swap(L, R);
    } else {
        int sub = rnd.next(0, 3);
        if (sub == 0) {
            k = 1;
            L = randomByDigits(rnd.next(1, 20));
            R = randomByDigits(rnd.next(1, 21));
            if (L > R) swap(L, R);
        } else if (sub == 1) {
            const long long bigPrimes[] = {11, 13, 17, 19, 23, 1000000007LL};
            k = randomSmoothK(1000000LL) * bigPrimes[rnd.next(0, 5)];
            if (k > MAX_K) k = MAX_K;
            L = randomByDigits(rnd.next(1, 18));
            R = randomByDigits(rnd.next(1, 20));
            if (L > R) swap(L, R);
        } else if (sub == 2) {
            k = randomSmoothK(1000000LL);
            L = randomByDigits(rnd.next(1, 20));
            u128 delta = static_cast<u128>(rnd.next(0, 50));
            R = (L + delta <= MAX_R) ? (L + delta) : MAX_R;
        } else {
            k = randomSmoothK(MAX_K);
            int p = rnd.next(1, 20);
            u128 pow10 = 1;
            for (int i = 0; i < p; ++i) pow10 *= 10;
            u128 back = static_cast<u128>(rnd.next(0, 20));
            L = (pow10 > back + 1) ? (pow10 - back) : 1;
            u128 fwd = static_cast<u128>(rnd.next(0, 20));
            R = (pow10 + fwd <= MAX_R) ? (pow10 + fwd) : MAX_R;
        }
    }

    println(k, toString128(L), toString128(R));
    return 0;
}
