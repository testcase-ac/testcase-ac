#include "testlib.h"
#include <string>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 5);
    string s;

    if (mode == 0) {
        int len = rnd.next(1, 20);
        int k = rnd.next(1, 6);
        string alpha;
        for (int i = 0; i < 26; ++i) alpha.push_back(char('a' + i));
        shuffle(alpha.begin(), alpha.end());
        alpha.resize(k);
        for (int i = 0; i < len; ++i) s.push_back(rnd.any(alpha));
    } else if (mode == 1) {
        int len = rnd.next(1, 20);
        string boundary = "abyz";
        for (int i = 0; i < len; ++i) s.push_back(rnd.any(boundary));
    } else if (mode == 2) {
        for (int i = 0; i < 26; ++i) s.push_back(char('a' + i));
        int extra = rnd.next(0, 10);
        for (int i = 0; i < extra; ++i) s.push_back(char('a' + rnd.next(0, 25)));
        shuffle(s.begin(), s.end());
    } else if (mode == 3) {
        int len = rnd.next(1, 25);
        char c = char('a' + rnd.next(0, 25));
        s.assign(len, c);
    } else if (mode == 4) {
        int len = rnd.next(1, 30);
        int maxC = rnd.next(0, 25);
        for (int i = 0; i < len; ++i) s.push_back(char('a' + rnd.next(0, maxC)));
    } else {
        int len = rnd.next(40, 100);
        int k = rnd.next(2, 26);
        string alpha;
        for (int i = 0; i < 26; ++i) alpha.push_back(char('a' + i));
        shuffle(alpha.begin(), alpha.end());
        alpha.resize(k);
        for (int i = 0; i < len; ++i) s.push_back(rnd.any(alpha));
    }

    println(s);
    return 0;
}
