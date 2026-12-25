#include "testlib.h"
#include <string>

using namespace std;

string fizzBuzz(long long x) {
    if (x % 15 == 0) return "FizzBuzz";
    if (x % 3 == 0) return "Fizz";
    if (x % 5 == 0) return "Buzz";
    return to_string(x);
}

bool parsePositiveCanonicalInt(const string& s, long long& out) {
    if (s.empty() || s[0] < '1' || s[0] > '9') {
        return false;
    }
    long long v = 0;
    for (char c : s) {
        if (c < '0' || c > '9') {
            return false;
        }
        v = v * 10 + (c - '0');
    }
    out = v;
    return true;
}

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    string lines[3];
    for (int i = 0; i < 3; ++i) {
        lines[i] = inf.readToken("(FizzBuzz|Fizz|Buzz|[1-9][0-9]{0,7})",
                                 format("line[%d]", i + 1).c_str());
        ensuref(lines[i].size() <= 8,
                "line %d length %d exceeds 8", i + 1, (int)lines[i].size());
        inf.readEoln();
    }
    inf.readEof();

    long long base = -1;
    for (int i = 0; i < 3; ++i) {
        long long val = 0;
        if (parsePositiveCanonicalInt(lines[i], val)) {
            base = val - i;
            break;
        }
    }
    ensuref(base >= 1, "input does not correspond to three consecutive FizzBuzz outputs");

    for (int i = 0; i < 3; ++i) {
        string expected = fizzBuzz(base + i);
        ensuref(lines[i] == expected,
                "line %d is '%s', expected '%s' for starting index %lld",
                i + 1, lines[i].c_str(), expected.c_str(), base);
    }

    return 0;
}
