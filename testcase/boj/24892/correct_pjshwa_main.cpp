#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>;

void fast_io() {
  cin.tie(0)->sync_with_stdio(0);
}

const int MOD = 1e9 + 7;

ll lpow(ll x, ll y, ll m) {
  ll r = 1;
  x %= m;
  while (y) {
    if (y & 1) r = (r * x) % m;
    x = (x * x) % m;
    y >>= 1;
  }
  return r;
}

struct Fraction {
  ll p, q;
  Fraction(__int128 a, __int128 b) {
    __int128 g = __gcd(a, b);
    p = (ll)(a / g);
    q = (ll)(b / g);
  }
  Fraction() : Fraction(0, 1) {}
  Fraction(ll x) : Fraction(x, 1) {}
  Fraction operator +(Fraction x) {
    return Fraction((__int128)p*x.q + (__int128)q*x.p, (__int128)q*x.q);
  }
  Fraction operator -(Fraction x) {
    return Fraction((__int128)p*x.q - (__int128)q*x.p, (__int128)q*x.q);
  }
  Fraction operator *(Fraction x) {
    return Fraction((__int128)p*x.p, (__int128)q*x.q);
  }
  Fraction operator /(Fraction x) {
    return Fraction((__int128)p*x.q, (__int128)q*x.p);
  }
  Fraction operator *(ll x) {
    return Fraction((__int128)p*x, q);
  }
  Fraction operator /(ll x) {
    return Fraction(p, (__int128)q*x);
  }
  bool operator <(Fraction &x) {
    return p*x.q < x.p*q;
  }
  bool operator >(Fraction &x) {
    return p*x.q > x.p*q;
  }
  bool operator <=(Fraction &x) {
    return p*x.q <= x.p*q;
  }
  bool operator >=(Fraction &x) {
    return p*x.q >= x.p*q;
  }
  bool operator ==(Fraction &x) {
    return p*x.q == x.p*q;
  }
  Fraction abs() {
    return Fraction(p > 0 ? p : -p, q > 0 ? q : -q);
  }
};

void solve() {
  int n, a, b;
  cin >> n >> a >> b;
  b -= a; a = 0;

  Fraction x[n + 1], y[n + 1];
  for (int i = 0; i <= n; i++) {
    x[i] = Fraction(b, n) * i;
    y[i] = (x[i] * (x[i] - Fraction(b))).abs();
  }

  // Shoelace formula
  Fraction ans = Fraction(0, 1);
  for (int i = 0; i <= n; i++) {
    int j = (i + 1) % (n + 1);
    ans = ans + x[i] * y[j] - x[j] * y[i];
  }
  ans = (ans / 2).abs();

  cout << (ans.p % MOD) * lpow(ans.q, MOD - 2, MOD) % MOD << '\n';
}

int main() {
  fast_io();

  int t = 1;
  // cin >> t;
  while (t--) solve();
}
