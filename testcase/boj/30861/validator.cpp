#include "testlib.h"
#include <string>
using namespace std;

static unsigned __int128 parseU128(const string& s) {
    unsigned __int128 v = 0;
    for (char c : s) {
        v = v * 10 + static_cast<unsigned>(c - '0');
    }
    return v;
}

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    inf.readLong(1LL, 100000000000000000LL, "k");
    inf.readSpace();
    string lStr = inf.readToken("[1-9][0-9]{0,20}", "L");
    inf.readSpace();
    string rStr = inf.readToken("[1-9][0-9]{0,20}", "R");
    inf.readEoln();
    inf.readEof();

    unsigned __int128 maxR = 1;
    for (int i = 0; i < 20; ++i) maxR *= 10;

    unsigned __int128 lVal = parseU128(lStr);
    unsigned __int128 rVal = parseU128(rStr);

    ensuref(lVal >= 1 && lVal <= maxR, "L out of range [1, 10^20]: %s", lStr.c_str());
    ensuref(rVal >= 1 && rVal <= maxR, "R out of range [1, 10^20]: %s", rStr.c_str());
    ensuref(lVal <= rVal, "L (%s) must not exceed R (%s)", lStr.c_str(), rStr.c_str());
}
