#include "testlib.h"
#include <string>
#include <utility>
using namespace std;

string genBinary(int len, double oneProb, bool allowLeadingZero) {
    string s(len, '0');
    for (int i = 0; i < len; ++i) {
        s[i] = (rnd.next() < oneProb) ? '1' : '0';
    }
    if (!allowLeadingZero && len > 1) {
        s[0] = '1';
    }
    return s;
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    string a, b;

    if (mode == 0) {
        int la = rnd.next(1, 12);
        int lb = rnd.next(1, 12);
        double p = rnd.next(0.1, 0.9);
        a = genBinary(la, p, rnd.next(0, 1) == 1);
        b = genBinary(lb, p, rnd.next(0, 1) == 1);
    } else if (mode == 1) {
        int la = rnd.next(13, 35);
        int lb = rnd.next(1, 35);
        double p = rnd.next(0.1, 0.9);
        a = genBinary(la, p, rnd.next(0, 1) == 1);
        b = genBinary(lb, p, rnd.next(0, 1) == 1);
    } else if (mode == 2) {
        int la = rnd.next(64, 80);
        int lb = rnd.next(64, 80);
        double p = rnd.next(0.2, 0.8);
        a = genBinary(la, p, rnd.next(0, 1) == 1);
        b = genBinary(lb, p, rnd.next(0, 1) == 1);
    } else if (mode == 3) {
        int la = rnd.next(1, 25);
        int lb = rnd.next(1, 25);
        int sub = rnd.next(0, 2);
        if (sub == 0) {
            a = string(la, '0');
            b = string(lb, '0');
        } else if (sub == 1) {
            a = string(la, '0');
            int lz = rnd.next(0, lb - 1);
            b = string(lz, '0') + genBinary(lb - lz, 0.5, false);
        } else {
            int lza = rnd.next(1, max(1, la - 1));
            int lzb = rnd.next(1, max(1, lb - 1));
            a = string(lza, '0') + genBinary(max(1, la - lza), 0.5, true);
            b = string(lzb, '0') + genBinary(max(1, lb - lzb), 0.5, true);
            if ((int)a.size() > 80) a.resize(80);
            if ((int)b.size() > 80) b.resize(80);
        }
    } else {
        int len = rnd.next(1, 80);
        int sub = rnd.next(0, 2);
        if (sub == 0) {
            a = string(len, '1');
            b = string(rnd.next(1, len), '1');
        } else if (sub == 1) {
            a = string(len, '1');
            b = string(rnd.next(0, max(0, len - 1)), '0') + "1";
            if ((int)b.size() > 80) b = "1";
        } else {
            a.resize(len);
            b.resize(len);
            for (int i = 0; i < len; ++i) {
                a[i] = (i % 2 == 0) ? '1' : '0';
                b[i] = (i % 2 == 0) ? '0' : '1';
            }
            if (rnd.next(0, 1) == 1) b.back() = '1';
        }
    }

    if (rnd.next(0, 1) == 1) swap(a, b);
    println(a, b);
    return 0;
}
