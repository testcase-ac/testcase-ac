#include "testlib.h"
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    // CHECK: Enforce 7-character rows with two leading and two trailing spaces on
    // rows 1, 2, 6, 7 (matching the original COCI format and official sample rows 2
    // and 6; the Korean text only mentions the first two spaces and exported samples
    // trimmed outer whitespace). Also allow any combination of 'o' and '.' on the 33
    // valid cells without requiring reachability from the initial game position.
    for (int r = 0; r < 7; ++r) {
        string line = inf.readLine();
        ensuref(line.size() == 7, "row %d must have length 7, got %d", r + 1, (int)line.size());
        for (int c = 0; c < 7; ++c) {
            bool corner = (r < 2 || r > 4) && (c < 2 || c > 4);
            if (corner) {
                ensuref(line[c] == ' ', "row %d col %d must be space", r + 1, c + 1);
            } else {
                ensuref(line[c] == 'o' || line[c] == '.',
                        "row %d col %d must be 'o' or '.', got '%c'", r + 1, c + 1, line[c]);
            }
        }
    }

    inf.readEof();
}
