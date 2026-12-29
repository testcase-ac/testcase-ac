#include "testlib.h"
#include <string>
#include <unordered_set>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    // Read number of students
    int N = inf.readInt(1, 100000, "N");
    inf.readEoln();

    // BOJ AC probe 105582962 confirmed student names are unique on official data.
    unordered_set<string> seenNames;
    seenNames.reserve(N);

    // Read each student's data
    for (int i = 0; i < N; i++) {
        // Name: 1 to 10 letters, uppercase or lowercase
        string name = inf.readToken("[A-Za-z]{1,10}", "name");
        ensuref(seenNames.insert(name).second, "Duplicate student name: %s", name.c_str());
        inf.readSpace();
        // Scores: integers between 1 and 100
        inf.readInt(1, 100, "kor");
        inf.readSpace();
        inf.readInt(1, 100, "eng");
        inf.readSpace();
        inf.readInt(1, 100, "math");
        inf.readEoln();
    }

    // No extra data
    inf.readEof();
    return 0;
}
