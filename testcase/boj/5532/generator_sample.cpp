#include "testlib.h"
#include <algorithm>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 5);
    int l = 2, a = 1, b = 1, c = 1, d = 1;

    auto pickPages = [&](int maxDays, int rate, int remMode) {
        int maxFull = min(maxDays, 1000 / rate);
        int days = rnd.next(1, max(1, maxFull));
        int pages = days * rate;
        if (remMode == 1 && rate > 1) {
            pages = (days - 1) * rate + 1;
        } else if (remMode == 2 && rate > 1) {
            pages = days * rate - 1;
        } else if (remMode == 3) {
            int lo = (days - 1) * rate + 1;
            int hi = min(1000, days * rate);
            pages = rnd.next(lo, hi);
        }
        return max(1, min(1000, pages));
    };

    if (mode == 0) {
        // Exact multiples of C and D
        l = rnd.next(2, 40);
        c = rnd.next(1, 100);
        d = rnd.next(1, 100);
        a = pickPages(l, c, 0);
        b = pickPages(l, d, 0);
    } else if (mode == 1) {
        // Near-multiple remainders (1 and rate-1) to test ceiling division
        l = rnd.next(2, 40);
        c = rnd.next(2, 100);
        d = rnd.next(2, 100);
        a = pickPages(l, c, rnd.next(1, 2));
        b = pickPages(l, d, rnd.next(1, 2));
    } else if (mode == 2) {
        // Tight vacation: answer is 0 or 1
        c = rnd.next(1, 100);
        d = rnd.next(1, 100);
        int maxL = rnd.next(2, 40);
        a = pickPages(maxL, c, rnd.next(0, 3));
        b = pickPages(maxL, d, rnd.next(0, 3));
        int needed = max((a + c - 1) / c, (b + d - 1) / d);
        l = max(2, min(40, needed + rnd.next(0, 1)));
    } else if (mode == 3) {
        // Asymmetric cases where daysA + daysB > L (catches summing instead of max)
        l = rnd.next(2, 40);
        c = rnd.next(1, 100);
        d = rnd.next(1, 100);
        int minDays = l / 2 + 1;
        int maxDaysA = min(l, (1000 + c - 1) / c);
        int maxDaysB = min(l, (1000 + d - 1) / d);
        int daysA = rnd.next(min(minDays, maxDaysA), maxDaysA);
        int daysB = rnd.next(min(minDays, maxDaysB), maxDaysB);
        a = rnd.next((daysA - 1) * c + 1, min(1000, daysA * c));
        b = rnd.next((daysB - 1) * d + 1, min(1000, daysB * d));
    } else if (mode == 4) {
        // Small pages (A <= C or B <= D) and extreme L
        l = rnd.next(0, 1) ? rnd.next(2, 5) : rnd.next(35, 40);
        c = rnd.next(1, 100);
        d = rnd.next(1, 100);
        a = rnd.next(1, min(1000, c));
        b = rnd.next(1, min(1000, l * d));
        if (rnd.next(0, 1)) {
            swap(a, b);
            swap(c, d);
        }
    } else {
        // General random valid case
        l = rnd.next(2, 40);
        c = rnd.next(1, 100);
        d = rnd.next(1, 100);
        a = rnd.next(1, min(1000, l * c));
        b = rnd.next(1, min(1000, l * d));
    }

    println(l);
    println(a);
    println(b);
    println(c);
    println(d);
    return 0;
}
