#include "testlib.h"
#include <cstdint>
#include <string>
#include <vector>

using namespace std;

int N, P;
string S;
int expectedVal;

struct StandardEval {
    const string& s;
    int p;
    int pos = 0;

    int parseExpr() {
        int v = parseTerm();
        while (pos < (int)s.size() && s[pos] == '+') {
            ++pos;
            v = (v + parseTerm()) % p;
        }
        return v;
    }

    int parseTerm() {
        int v = parseFactor();
        while (pos < (int)s.size() && s[pos] == '*') {
            ++pos;
            v = (v * parseFactor()) % p;
        }
        return v;
    }

    int parseFactor() {
        if (s[pos] == '(') {
            ++pos;
            int v = parseExpr();
            ++pos; // ')'
            return v;
        }
        int v = 0;
        while (pos < (int)s.size() && s[pos] >= '0' && s[pos] <= '9') {
            v = (v * 10 + (s[pos] - '0')) % p;
            ++pos;
        }
        return v;
    }
};

struct BrokenEval {
    const string& s;
    int p;
    InStream& stream;
    int pos = 0;

    bool isDigit(char c) const {
        return c >= '0' && c <= '9';
    }

    uint32_t parseExpr() {
        vector<uint32_t> vals;
        vector<char> ops;

        vals.push_back(parseFactor());
        while (pos < (int)s.size() && (s[pos] == '+' || s[pos] == '*')) {
            ops.push_back(s[pos]);
            ++pos;
            vals.push_back(parseFactor());
        }

        int k = (int)vals.size();
        const uint32_t allMask = (1u << p) - 1u;
        vector<vector<uint32_t>> dp(k, vector<uint32_t>(k, 0));
        for (int i = 0; i < k; ++i) {
            dp[i][i] = vals[i];
        }

        for (int len = 2; len <= k; ++len) {
            for (int l = 0; l + len <= k; ++l) {
                int r = l + len - 1;
                uint32_t mask = 0;
                for (int mid = l; mid < r; ++mid) {
                    uint32_t left = dp[l][mid];
                    uint32_t right = dp[mid + 1][r];
                    if (ops[mid] == '+') {
                        for (uint32_t rm = right; rm; rm &= rm - 1) {
                            int b = __builtin_ctz(rm);
                            if (b == 0) {
                                mask |= left;
                            } else {
                                mask |= ((left << b) | (left >> (p - b))) & allMask;
                            }
                        }
                    } else {
                        for (uint32_t lm = left; lm; lm &= lm - 1) {
                            int a = __builtin_ctz(lm);
                            for (uint32_t rm = right; rm; rm &= rm - 1) {
                                int b = __builtin_ctz(rm);
                                mask |= (1u << ((a * b) % p));
                            }
                        }
                    }
                    if (mask == allMask) {
                        break;
                    }
                }
                dp[l][r] = mask;
            }
        }
        return dp[0][k - 1];
    }

    uint32_t parseFactor() {
        if (pos >= (int)s.size()) {
            stream.quitf(_wa, "unexpected end of expression T at position %d", pos);
        }
        if (s[pos] == '(') {
            ++pos;
            uint32_t mask = parseExpr();
            if (pos >= (int)s.size() || s[pos] != ')') {
                stream.quitf(_wa, "expected ')' in T at position %d", pos);
            }
            ++pos;
            return mask;
        }
        if (!isDigit(s[pos])) {
            stream.quitf(_wa, "expected digit or '(' in T at position %d, found '%c'", pos, s[pos]);
        }
        int v = 0;
        while (pos < (int)s.size() && isDigit(s[pos])) {
            v = (v * 10 + (s[pos] - '0')) % p;
            ++pos;
        }
        return (1u << v);
    }
};

void readAns(InStream& stream) {
    int m = stream.readInt(1, 100, "M");
    string t = stream.readToken("[0-9+*()]{1,100}", "T");
    if ((int)t.size() != m) {
        stream.quitf(_wa, "length of T (%d) does not match M (%d)", (int)t.size(), m);
    }
    if (!stream.seekEof()) {
        stream.quitf(_wa, "extra output after T");
    }

    int si = 0;
    for (int ti = 0; ti < m; ++ti) {
        if (si < N && S[si] == t[ti]) {
            ++si;
        } else if (t[ti] != '(' && t[ti] != ')') {
            stream.quitf(_wa, "T cannot be obtained from S by inserting only parentheses (mismatch at index %d: '%c')",
                         ti + 1, t[ti]);
        }
    }
    if (si != N) {
        stream.quitf(_wa, "T is missing characters from S (matched %d of %d)", si, N);
    }

    BrokenEval evaluator{t, P, stream, 0};
    uint32_t reachable = evaluator.parseExpr();
    if (evaluator.pos != m) {
        stream.quitf(_wa, "unexpected trailing character '%c' in T at position %d",
                     t[evaluator.pos], evaluator.pos);
    }

    uint32_t targetMask = (1u << expectedVal);
    if (reachable != targetMask) {
        if ((reachable & targetMask) == 0) {
            int got = __builtin_ctz(reachable);
            stream.quitf(_wa, "T evaluates to %d (mod %d), expected %d", got, P, expectedVal);
        }
        uint32_t badMask = reachable & ~targetMask;
        int other = __builtin_ctz(badMask);
        stream.quitf(_wa, "T is ambiguous on broken calculator: can evaluate to %d instead of %d (mod %d)",
                     other, expectedVal, P);
    }
}

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    N = inf.readInt(1, 50, "N");
    P = inf.readInt(2, 20, "P");
    S = inf.readToken("[0-9+*()]{1,50}", "S");

    StandardEval stdEval{S, P, 0};
    expectedVal = stdEval.parseExpr();

    readAns(ans);
    readAns(ouf);

    quitf(_ok, "valid unambiguous expression matching %d (mod %d)", expectedVal, P);
}
