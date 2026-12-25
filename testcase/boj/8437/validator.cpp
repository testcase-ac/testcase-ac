#include "testlib.h"
#include <string>
using namespace std;

namespace {

bool isLessOrEqual(const string& a, const string& b) {
    if (a.size() != b.size()) {
        return a.size() < b.size();
    }
    return a <= b;
}

}  // namespace

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    const string maxTotal = "1" + string(100, '0');

    string total = inf.readToken("[1-9][0-9]{0,100}", "total");
    inf.readEoln();
    string diff = inf.readToken("[1-9][0-9]{0,100}", "diff");
    inf.readEoln();
    inf.readEof();

    ensuref(isLessOrEqual(total, maxTotal), "total exceeds 10^100: %s", total.c_str());

    // CHECK: Statement requires both input numbers to be positive integers and both girls
    // to have whole apples, which requires total >= diff (allowing Natalia to have 0 apples)
    // and identical parity of total and diff.
    ensuref(isLessOrEqual(diff, total), "diff exceeds total: diff=%s, total=%s",
            diff.c_str(), total.c_str());
    ensuref(((total.back() - '0') % 2) == ((diff.back() - '0') % 2),
            "total and diff must have the same parity: total=%s, diff=%s",
            total.c_str(), diff.c_str());
}
