#include "testlib.h"
#include <algorithm>
#include <string>
#include <utility>
using namespace std;

namespace {

bool isLessOrEqual(const string& a, const string& b) {
    if (a.size() != b.size()) {
        return a.size() < b.size();
    }
    return a <= b;
}

string randomPositiveOfLength(int len) {
    string s(len, '0');
    s[0] = char('1' + rnd.next(9));
    for (int i = 1; i < len; ++i) {
        s[i] = char('0' + rnd.next(10));
    }
    return s;
}

string decrementOne(string s) {
    int i = static_cast<int>(s.size()) - 1;
    while (i >= 0 && s[i] == '0') {
        s[i] = '9';
        --i;
    }
    if (i >= 0) {
        --s[i];
    }
    if (s.size() > 1 && s[0] == '0') {
        s.erase(s.begin());
    }
    return s;
}

void fixParity(const string& total, string& diff) {
    if (((total.back() - '0') & 1) == ((diff.back() - '0') & 1)) {
        return;
    }
    if (diff != "1") {
        diff = decrementOne(diff);
    } else {
        diff = "2";
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(5);
    string total;
    string diff;

    if (mode == 0) {
        long long s = rnd.next(1LL, 100LL);
        long long d = rnd.next(1LL, s);
        total = to_string(s);
        diff = to_string(d);
    } else if (mode == 1) {
        long long s = rnd.next(1000000000LL, 9000000000000000000LL);
        long long d = rnd.next(1LL, s);
        total = to_string(s);
        diff = to_string(d);
    } else if (mode == 2) {
        int lenS = rnd.next(19, 100);
        int lenD = rnd.next(1, lenS);
        total = randomPositiveOfLength(lenS);
        diff = randomPositiveOfLength(lenD);
        if (!isLessOrEqual(diff, total)) {
            swap(total, diff);
        }
    } else if (mode == 3) {
        int len = rnd.next(19, 100);
        total = randomPositiveOfLength(len);
        diff = total;
        int prefix = rnd.next(1, len - 1);
        int pos = -1;
        for (int i = prefix; i < len; ++i) {
            if (total[i] > '0') {
                pos = i;
                break;
            }
        }
        if (pos != -1) {
            diff[pos] = char('0' + rnd.next(0, total[pos] - '0' - 1));
            for (int i = pos + 1; i < len; ++i) {
                diff[i] = char('0' + rnd.next(10));
            }
        }
    } else {
        int sub = rnd.next(3);
        int zeros = rnd.next(18, 100);
        if (sub == 0) {
            total = "1" + string(zeros, '0');
            if (rnd.next(2) == 0) {
                diff = to_string(rnd.next(1, 20));
            } else {
                diff = total;
            }
        } else if (sub == 1) {
            int len = rnd.next(19, 100);
            total = string(len, '9');
            diff = randomPositiveOfLength(rnd.next(1, len));
        } else {
            int len = rnd.next(19, 99);
            total = "1" + string(len, '0');
            diff = string(len, '9');
        }
    }

    fixParity(total, diff);

    println(total);
    println(diff);
    return 0;
}
