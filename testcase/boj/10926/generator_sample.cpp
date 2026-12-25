#include "testlib.h"
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int len;
    if (mode == 0) len = rnd.next(1, 10);
    else if (mode == 1) len = rnd.next(11, 25);
    else if (mode == 2) len = (rnd.next(0, 2) == 0) ? 50 : rnd.next(26, 50);
    else len = rnd.next(1, 20);

    string s;
    s.reserve(len);
    if (mode == 3) {
        // Restricted alphabet or repeated character
        int maxOff = (rnd.next(0, 1) == 0) ? 0 : rnd.next(1, 4);
        char base = static_cast<char>('a' + rnd.next(0, 25 - maxOff));
        for (int i = 0; i < len; ++i) {
            s.push_back(static_cast<char>(base + rnd.next(0, maxOff)));
        }
    } else {
        int alphaSize = rnd.next(2, 26);
        for (int i = 0; i < len; ++i) {
            s.push_back(static_cast<char>('a' + rnd.next(0, alphaSize - 1)));
        }
    }

    println(s);
    return 0;
}
