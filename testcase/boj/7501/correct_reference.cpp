#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u128 = unsigned __int128;

ll mulmod(ll a, ll b, ll m) {
    u128 res = (u128)a * b;
    return (ll)(res % m);
}

ll powmod(ll a, ll e, ll m) {
    ll res = 1 % m;
    a %= m;
    while (e) {
        if (e & 1) res = mulmod(res, a, m);
        a = mulmod(a, a, m);
        e >>= 1;
    }
    return res;
}

bool isPrimeDet(ll n) {
    if (n < 2) return false;
    for (ll p : {2LL, 3LL, 5LL, 7LL, 11LL, 13LL, 17LL, 19LL, 23LL, 29LL, 31LL, 37LL}) {
        if (n % p == 0) return n == p;
    }
    ll d = n - 1, s = 0;
    while ((d & 1) == 0) {
        d >>= 1; s++;
    }
    for (ll a : {2LL, 325LL, 9375LL, 28178LL, 450775LL, 9780504LL, 1795265022LL}) {
        if (a % n == 0) continue;
        ll x = powmod(a, d, n);
        if (x == 1 || x == n-1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = mulmod(x, x, n);
            if (x == n-1) {
                comp = false;
                break;
            }
        }
        if (comp) return false;
    }
    return true;
}

mt19937_64 rng((unsigned)time(nullptr));
ll pollards_rho(ll n) {
    if (n % 2 == 0) return 2;
    if (n % 3 == 0) return 3;
    ll c = uniform_int_distribution<ll>(1, n-1)(rng);
    ll x = uniform_int_distribution<ll>(0, n-1)(rng);
    ll y = x;
    ll d = 1;
    auto f = [&](ll v) { return (mulmod(v, v, n) + c) % n; };
    while (d == 1) {
        x = f(x);
        y = f(f(y));
        d = gcd(llabs(x - y), n);
        if (d == n) {
            return pollards_rho(n);
        }
    }
    return d;
}

void factorRec(ll n, map<ll,int> &mp) {
    if (n == 1) return;
    if (isPrimeDet(n)) {
        mp[n]++;
        return;
    }
    ll d = pollards_rho(n);
    factorRec(d, mp);
    factorRec(n / d, mp);
}

ll legendre(ll m, ll p) {
    ll cnt = 0;
    while (m > 0) {
        m /= p;
        cnt += m;
    }
    return cnt;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    ll A, B;
    cin >> A >> B;
    
    vector<ll> validKeys;
    
    for (ll K = A; K <= B; ++K) {
        if (K % 2 == 0) continue;
        map<ll,int> fac;
        factorRec(K, fac);
        
        bool divisible = true;
        ll m = K - 1;
        for (auto &pe : fac) {
            ll p = pe.first;
            int e = pe.second;
            ll cnt = legendre(m, p);
            if (cnt < 2LL * e) {
                divisible = false;
                break;
            }
        }
        
        if (!divisible) {
            validKeys.push_back(K);
        }
    }
    
    for (int i = 0; i < validKeys.size(); ++i) {
        if (i > 0) cout << " ";
        cout << validKeys[i];
    }
    cout << "\n";
    
    return 0;
}
