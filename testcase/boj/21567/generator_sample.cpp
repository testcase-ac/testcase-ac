#include "testlib.h"
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    vector<int> nums(3);

    if (mode == 0) {
        for (int i = 0; i < 3; ++i) {
            nums[i] = rnd.next(1, 1000);
        }
    } else if (mode == 1) {
        for (int i = 0; i < 3; ++i) {
            nums[i] = rnd.next(1000, 100000);
        }
    } else if (mode == 2) {
        for (int i = 0; i < 3; ++i) {
            nums[i] = rnd.next(100000, 999999);
        }
    } else if (mode == 3) {
        vector<int> special = {1, 9, 10, 11, 99, 100, 101, 999, 1000, 9999, 10000, 99999, 100000, 999999};
        for (int i = 0; i < 3; ++i) {
            nums[i] = rnd.any(special);
        }
    } else {
        nums[0] = rnd.next(1, 20);
        nums[1] = rnd.next(100000, 999999);
        nums[2] = rnd.next(100000, 999999);
        shuffle(nums.begin(), nums.end());
    }

    for (int x : nums) {
        println(x);
    }
    return 0;
}
