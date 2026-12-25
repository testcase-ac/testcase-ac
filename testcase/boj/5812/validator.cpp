#include "testlib.h"
#include <string>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int l = inf.readInt(1, 1000000, "L");
    inf.readEoln();

    vector<int> textLen;
    textLen.reserve(l + 1);
    textLen.push_back(0);

    for (int i = 1; i <= l; ++i) {
        string op = inf.readToken("T|U|P", "op");
        inf.readSpace();
        if (op == "T") {
            inf.readToken("[a-z]", "letter");
            textLen.push_back(textLen.back() + 1);
        } else if (op == "U") {
            int cmdCount = static_cast<int>(textLen.size()) - 1;
            ensuref(cmdCount >= 1,
                    "line %d: UndoCommands called with no previous commands", i);
            int u = inf.readInt(1, cmdCount, "U");
            textLen.push_back(textLen[cmdCount - u]);
        } else {
            int curLen = textLen.back();
            ensuref(curLen >= 1,
                    "line %d: GetLetter called on empty text", i);
            inf.readInt(0, curLen - 1, "P");
        }
        inf.readEoln();
    }

    inf.readEof();
}
