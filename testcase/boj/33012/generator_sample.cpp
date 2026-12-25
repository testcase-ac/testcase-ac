#include "testlib.h"

using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 9);
    int n = 1;

    if (mode < 6) {
        // Small hand-checkable values covering all mod-4 and mod-8 residues
        n = rnd.next(1, 16);
    } else if (mode < 9) {
        // Medium values
        n = rnd.next(17, 60);
    } else {
        // Larger-but-compact values
        n = rnd.next(61, 150);
    }

    println(n);
    return 0;
}
