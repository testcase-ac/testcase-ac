#include "testlib.h"
#include <algorithm>
#include <string>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int totalOps = (mode == 4) ? rnd.next(15, 40) : rnd.next(2, 30);
    int maxAlpha = rnd.next(0, 1) ? rnd.next(2, 5) : 26;

    auto randLetter = [&]() {
        return static_cast<char>('a' + rnd.next(0, maxAlpha - 1));
    };

    vector<string> ops;
    vector<int> textLen = {0};
    vector<char> isUndoCmd = {0};
    int queryCount = 0;

    auto addType = [&]() {
        char c = randLetter();
        ops.push_back(string("T ") + c);
        textLen.push_back(textLen.back() + 1);
        isUndoCmd.push_back(0);
    };

    auto addUndo = [&](int u) {
        int cmdCount = static_cast<int>(textLen.size()) - 1;
        ops.push_back("U " + to_string(u));
        textLen.push_back(textLen[cmdCount - u]);
        isUndoCmd.push_back(1);
    };

    auto addQuery = [&]() {
        int curLen = textLen.back();
        int p = 0;
        int pick = rnd.next(0, 3);
        if (pick == 0) {
            p = 0;
        } else if (pick == 1) {
            p = curLen - 1;
        } else {
            p = rnd.next(0, curLen - 1);
        }
        ops.push_back("P " + to_string(p));
        ++queryCount;
    };

    if (mode == 3) {
        // Offline queries: all commands first, then queries at the end
        int numQueries = rnd.next(1, max(1, totalOps / 3));
        int numCmds = max(1, totalOps - numQueries);
        for (int i = 0; i < numCmds; ++i) {
            int cmdCount = static_cast<int>(textLen.size()) - 1;
            bool needNonEmpty = (i == numCmds - 1);
            if (cmdCount == 0 || (needNonEmpty && textLen.back() == 0) || rnd.next(0, 2) != 0) {
                addType();
            } else {
                int u = rnd.next(1, cmdCount);
                if (needNonEmpty && textLen[cmdCount - u] == 0) {
                    addType();
                } else {
                    addUndo(u);
                }
            }
        }
        if (textLen.back() == 0) {
            addType();
        }
        for (int i = 0; i < numQueries; ++i) {
            addQuery();
        }
    } else {
        double pUndo = (mode == 0) ? 0.0 : (mode == 2 ? rnd.next(0.35, 0.55) : rnd.next(0.15, 0.35));
        double pQuery = rnd.next(0.2, 0.4);

        for (int i = 0; i < totalOps; ++i) {
            int remaining = totalOps - i;
            if (queryCount == 0 && remaining == 1) {
                if (textLen.back() == 0) {
                    addType();
                }
                addQuery();
                break;
            }
            if (queryCount == 0 && remaining == 2 && textLen.back() == 0) {
                addType();
                continue;
            }

            int cmdCount = static_cast<int>(textLen.size()) - 1;
            double r = rnd.next();
            if (r < pQuery && textLen.back() > 0) {
                addQuery();
            } else if (r < pQuery + pUndo && cmdCount > 0) {
                if (mode == 1) {
                    // Non-nested undo: only undo consecutive trailing Type commands
                    int trailingTypes = 0;
                    while (trailingTypes < cmdCount && !isUndoCmd[cmdCount - trailingTypes]) {
                        ++trailingTypes;
                    }
                    if (trailingTypes > 0) {
                        addUndo(rnd.next(1, trailingTypes));
                    } else {
                        addType();
                    }
                } else {
                    int u = rnd.next(0, 2) == 0 ? rnd.next(1, min(cmdCount, 3)) : rnd.next(1, cmdCount);
                    addUndo(u);
                }
            } else {
                addType();
            }
        }
    }

    println(static_cast<int>(ops.size()));
    for (const string& op : ops) {
        println(op);
    }
    return 0;
}
