#include "testlib.h"
#include <string>

using namespace std;

struct BnfParser {
    const string& s;
    int pos = 0;

    bool isDigit(char c) const {
        return c >= '0' && c <= '9';
    }

    void parseExpr() {
        parseTerm();
        while (pos < (int)s.size() && s[pos] == '+') {
            ++pos;
            parseTerm();
        }
    }

    void parseTerm() {
        parseFactor();
        while (pos < (int)s.size() && s[pos] == '*') {
            ++pos;
            parseFactor();
        }
    }

    void parseFactor() {
        ensuref(pos < (int)s.size(), "unexpected end of expression at position %d", pos);
        if (s[pos] == '(') {
            ++pos;
            parseExpr();
            ensuref(pos < (int)s.size() && s[pos] == ')',
                    "expected ')' at position %d", pos);
            ++pos;
        } else {
            parseNumber();
        }
    }

    void parseNumber() {
        ensuref(pos < (int)s.size() && isDigit(s[pos]),
                "expected digit at position %d", pos);
        while (pos < (int)s.size() && isDigit(s[pos])) {
            ++pos;
        }
    }
};

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 50, "N");
    inf.readSpace();
    inf.readInt(2, 20, "P");
    inf.readEoln();

    string s = inf.readToken("[0-9+*()]{1,50}", "S");
    inf.readEoln();
    inf.readEof();

    ensuref((int)s.size() == n,
            "expression length %d does not match N=%d", (int)s.size(), n);

    BnfParser parser{s, 0};
    parser.parseExpr();
    ensuref(parser.pos == n,
            "unparsed trailing character '%c' at position %d", s[parser.pos], parser.pos);

    return 0;
}
