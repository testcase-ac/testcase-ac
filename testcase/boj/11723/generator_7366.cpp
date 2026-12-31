#include "testlib.h"
#include <vector>
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    // Mode targeting duplicate-element bugs (e.g., list-based `add` or `all`+`add`
    // without deduplication, paired with `toggle` or `remove` deleting only one copy).
    if (rnd.next(100) < 35) {
        int target = (rnd.next(5) == 0) ? rnd.any(vector<int>{1, 20}) : rnd.next(1, 20);
        vector<int> pool = {target};
        int extraPool = rnd.next(0, 2);
        while ((int)pool.size() < 1 + extraPool) {
            int y = rnd.next(1, 20);
            bool dup = false;
            for (int v : pool) if (v == y) dup = true;
            if (!dup) pool.push_back(y);
        }

        vector<string> ops;
        int startWithAll = rnd.next(2);
        int copies;
        if (startWithAll) {
            ops.push_back("all");
            copies = rnd.next(2, 4);
            for (int i = 0; i < copies - 1; ++i)
                ops.push_back("add " + to_string(target));
        } else {
            if (rnd.next(3) == 0) ops.push_back("empty");
            copies = rnd.next(2, 4);
            for (int i = 0; i < copies; ++i)
                ops.push_back("add " + to_string(target));
        }

        // Optionally interleave noise ops on other elements in the small pool.
        if (pool.size() > 1) {
            int noise = rnd.next(0, 2);
            vector<string> opNames = {"add", "remove", "check", "toggle"};
            for (int i = 0; i < noise; ++i) {
                int y = pool[rnd.next(1, (int)pool.size() - 1)];
                int idx = rnd.next(1, (int)ops.size());
                ops.insert(ops.begin() + idx, rnd.any(opNames) + " " + to_string(y));
            }
        }

        // Apply either an odd number of toggles (< copies) or a single remove.
        if (rnd.next(4) != 0) {
            int toggles = (copies >= 4 && rnd.next(2) == 0) ? 3 : 1;
            for (int i = 0; i < toggles; ++i)
                ops.push_back("toggle " + to_string(target));
        } else {
            ops.push_back("remove " + to_string(target));
        }
        ops.push_back("check " + to_string(target));

        // Optional short tail so sequences vary while staying compact.
        int tail = rnd.next(0, 2);
        vector<string> opNames = {"add", "remove", "check", "toggle"};
        for (int i = 0; i < tail; ++i) {
            ops.push_back(rnd.any(opNames) + " " + to_string(rnd.any(pool)));
        }

        println((int)ops.size());
        for (const string& line : ops) println(line);
        return 0;
    }

    // Choose number of operations: small or medium
    int M;
    if (rnd.next(2) == 0) M = rnd.next(6, 10);
    else M = rnd.next(15, 30);
    // Operation types: 0=add,1=remove,2=check,3=toggle,4=all,5=empty
    vector<int> weights = {2, 2, 3, 2, 1, 1};
    vector<int> typePool;
    for (int t = 0; t < 6; ++t)
        for (int k = 0; k < weights[t]; ++k)
            typePool.push_back(t);
    vector<int> types(M);
    for (int i = 0; i < M; ++i)
        types[i] = rnd.any(typePool);
    // Ensure each operation type appears at least once
    vector<bool> have(6, false);
    for (int t : types) have[t] = true;
    for (int t = 0; t < 6; ++t) {
        if (!have[t]) {
            int idx = rnd.next(0, M - 1);
            types[idx] = t;
        }
    }
    // Output
    println(M);
    for (int i = 0; i < M; ++i) {
        int t = types[i];
        if (t == 4) {
            println("all");
        } else if (t == 5) {
            println("empty");
        } else {
            string op;
            if (t == 0) op = "add";
            else if (t == 1) op = "remove";
            else if (t == 2) op = "check";
            else op = "toggle";
            int x;
            // 10% chance to pick boundary 1 or 20, else uniform
            if (rnd.next(9) == 0) x = rnd.any(vector<int>{1, 20});
            else x = rnd.next(1, 20);
            println(op, x);
        }
    }
    return 0;
}
