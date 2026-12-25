#include "testlib.h"
#include <string>

using namespace std;

string fizzBuzz(long long x) {
    if (x % 15 == 0) return "FizzBuzz";
    if (x % 3 == 0) return "Fizz";
    if (x % 5 == 0) return "Buzz";
    return to_string(x);
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    long long base = 1;

    if (mode == 0) {
        // Small values covering all 15 mod-15 patterns
        base = rnd.next(1, 45);
    } else if (mode == 1) {
        // Medium values
        base = rnd.next(46, 10000);
    } else if (mode == 2) {
        // Large values up to 8 digits
        base = rnd.next(10001, 99999998);
    } else {
        // Near the upper length-8 boundary (including 99999998 -> 100000001)
        base = rnd.next(99999950, 99999998);
    }

    for (int i = 0; i < 3; ++i) {
        println(fizzBuzz(base + i));
    }

    return 0;
}
