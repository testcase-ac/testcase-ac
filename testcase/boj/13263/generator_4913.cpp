#include "testlib.h"
#include <set>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    // Three upper-bound tiers: tiny (hand-traceable logic), medium (32-bit overflow),
    // and full scale (64-bit cross-product overflow / sentinels).
    static const long long BUCKETS[] = {20LL, 100000LL, 1000000000LL};
    const int numBuckets = (int)(sizeof(BUCKETS) / sizeof(BUCKETS[0]));

    int bucketA = rnd.next(0, numBuckets - 1);
    int bucketB = (rnd.next(0, 1) == 0) ? bucketA : rnd.next(0, numBuckets - 1);

    long long maxA = BUCKETS[bucketA];
    long long maxB = BUCKETS[bucketB];

    int minN = (maxA >= 100000LL || maxB >= 100000LL) ? 4 : 2;
    int n = rnd.wnext(12 - minN + 1, rnd.next(-1, 1)) + minN;

    long long capA = rnd.next((long long)n, maxA);
    long long capB = rnd.next((long long)(n - 1), maxB);

    set<long long> sa, sb;
    sa.insert(1);
    while ((int)sa.size() < n) {
        sa.insert(rnd.next(2LL, capA));
    }
    sb.insert(0);
    while ((int)sb.size() < n) {
        sb.insert(rnd.next(1LL, capB));
    }

    vector<long long> a(sa.begin(), sa.end());
    vector<long long> b(sb.rbegin(), sb.rend());

    println(n);
    println(a);
    println(b);
    return 0;
}
