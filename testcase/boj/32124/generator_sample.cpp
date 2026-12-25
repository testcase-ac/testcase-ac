#include "testlib.h"
#include <algorithm>
#include <string>

using namespace std;

string genNumber(int maxLen, int p) {
    int type = rnd.next(0, 4);
    if (type == 0) {
        return "0";
    }
    if (type == 1 && maxLen >= 2) {
        string s = to_string(p);
        if ((int)s.size() <= maxLen) {
            return s;
        }
    }
    int len = rnd.next(1, min(maxLen, 3));
    if (len == 1) {
        return string(1, char('0' + rnd.next(0, 9)));
    }
    string res;
    res.push_back(char('1' + rnd.next(0, 8)));
    for (int i = 1; i < len; ++i) {
        res.push_back(char('0' + rnd.next(0, 9)));
    }
    return res;
}

string genExpr(int budget, bool allowParens, int depth, int p, int opBias) {
    if (budget <= 2 || depth >= 4) {
        return genNumber(max(1, min(budget, 2)), p);
    }

    // Decide whether to generate a single factor or a chain of factors
    if (allowParens && budget >= 3 && rnd.next(0, 4) == 0) {
        return "(" + genExpr(budget - 2, allowParens, depth + 1, p, opBias) + ")";
    }

    string res;
    int first = 1;
    while (true) {
        int remaining = budget - (int)res.size() - (first ? 0 : 1);
        if (remaining <= 0) {
            break;
        }
        if (!first) {
            char op;
            if (opBias == 0) {
                op = rnd.next(0, 1) ? '+' : '*';
            } else if (opBias == 1) {
                op = (rnd.next(0, 3) == 0) ? '+' : '*';
            } else {
                op = (rnd.next(0, 3) == 0) ? '*' : '+';
            }
            res.push_back(op);
        }

        string factor;
        if (allowParens && remaining >= 5 && depth < 3 && rnd.next(0, 2) == 0) {
            int subBudget = rnd.next(3, min(remaining - 2, 12));
            factor = "(" + genExpr(subBudget, allowParens, depth + 1, p, opBias) + ")";
        } else {
            int numMax = min(remaining, rnd.next(0, 3) == 0 ? 3 : 1);
            factor = genNumber(numMax, p);
        }
        res += factor;
        first = 0;

        if ((int)res.size() + 2 > budget || rnd.next(0, 4) == 0) {
            break;
        }
    }
    return res;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int p = (rnd.next(0, 4) == 0) ? rnd.next(2, 4) : rnd.next(2, 20);
    string s;

    if (mode == 0) {
        // Minimal / tiny expressions
        int sub = rnd.next(0, 2);
        if (sub == 0) {
            s = genNumber(rnd.next(1, 5), p);
        } else if (sub == 1) {
            s = genNumber(2, p) + (rnd.next(0, 1) ? "+" : "*") + genNumber(2, p);
        } else {
            s = "(" + genNumber(2, p) + ")";
        }
    } else if (mode == 1) {
        // Subtask 1: flat expressions without parentheses
        int budget = (rnd.next(0, 4) == 0) ? rnd.next(25, 50) : rnd.next(3, 24);
        int opBias = rnd.next(0, 2);
        s = genExpr(budget, false, 0, p, opBias);
    } else if (mode == 2) {
        // Subtask 2: general expressions with parentheses
        int budget = (rnd.next(0, 4) == 0) ? rnd.next(25, 50) : rnd.next(5, 24);
        int opBias = rnd.next(0, 2);
        s = genExpr(budget, true, 0, p, opBias);
    } else if (mode == 3) {
        // Dense chain of single-digit + and * (stresses M <= 100 bound)
        int terms = rnd.next(3, 25); // length = 2*terms - 1 <= 49
        for (int i = 0; i < terms; ++i) {
            if (i > 0) {
                s.push_back(rnd.next(0, 1) ? '+' : '*');
            }
            s.push_back(char('0' + rnd.next(0, 9)));
        }
    } else {
        // Redundant nested parentheses + mixed ops
        int budget = rnd.next(6, 22);
        s = genExpr(budget, true, 0, p, 0);
        int extra = rnd.next(1, 3);
        while (extra-- > 0 && (int)s.size() + 2 <= 50) {
            s = "(" + s + ")";
        }
    }

    println((int)s.size(), p);
    println(s);
    return 0;
}
