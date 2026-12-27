#include "testlib.h"

#include <vector>

using namespace std;

long long kValue;
int mValue;
int totalMessages;

struct Claim {
    bool impossible;
};

Claim readClaim(InStream& stream) {
    long long first = stream.readLong(-1, kValue - 1, "drum[1] or -1");

    if (first == -1) {
        if (!stream.seekEof()) {
            stream.quitf(_wa, "extra output after -1");
        }
        return {true};
    }

    const int maxDigit = static_cast<int>(kValue - 1);
    vector<unsigned char> seen(totalMessages, 0);

    if (mValue == 1) {
        seen[static_cast<int>(first)] = 1;
        for (int i = 1; i < totalMessages; ++i) {
            int val = stream.readInt(0, maxDigit);
            if (seen[val]) {
                stream.quitf(_wa, "message window starting at position %d is repeated", i + 1);
            }
            seen[val] = 1;
        }
        if (!stream.seekEof()) {
            stream.quitf(_wa, "extra output after drum sequence");
        }
        return {false};
    }

    const long long highPlace = totalMessages / kValue;
    vector<int> prefix(mValue - 1);
    vector<int> window(mValue);
    prefix[0] = static_cast<int>(first);
    window[0] = prefix[0];
    long long code = first;

    for (int i = 1; i < mValue - 1; ++i) {
        int val = stream.readInt(0, maxDigit);
        prefix[i] = val;
        window[i] = val;
        code = code * kValue + val;
    }

    int head = 0;
    for (int i = mValue - 1; i < totalMessages; ++i) {
        int val = stream.readInt(0, maxDigit);
        code = code * kValue + val;
        int tail = (head == 0) ? (mValue - 1) : (head - 1);
        window[tail] = val;

        int id = static_cast<int>(code);
        int start = i - (mValue - 1);
        if (seen[id]) {
            stream.quitf(_wa, "message window starting at position %d is repeated", start + 1);
        }
        seen[id] = 1;

        code -= static_cast<long long>(window[head]) * highPlace;
        if (++head == mValue) {
            head = 0;
        }
    }

    if (!stream.seekEof()) {
        stream.quitf(_wa, "extra output after drum sequence");
    }

    for (int j = 0; j < mValue - 1; ++j) {
        int val = prefix[j];
        code = code * kValue + val;
        int id = static_cast<int>(code);
        int start = totalMessages - (mValue - 1) + j;
        if (seen[id]) {
            stream.quitf(_wa, "message window starting at position %d is repeated", start + 1);
        }
        seen[id] = 1;

        int tail = (head == 0) ? (mValue - 1) : (head - 1);
        window[tail] = val;
        code -= static_cast<long long>(window[head]) * highPlace;
        if (++head == mValue) {
            head = 0;
        }
    }

    return {false};
}

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    kValue = inf.readLong();
    mValue = inf.readInt();

    long long combinations = 1;
    for (int i = 0; i < mValue; ++i) {
        combinations *= kValue;
    }
    totalMessages = static_cast<int>(combinations);

    Claim jury = readClaim(ans);
    Claim participant = readClaim(ouf);

    if (jury.impossible) {
        if (participant.impossible) {
            quitf(_ok, "both outputs claim impossible");
        }
        quitf(_fail, "participant supplied a valid drum while jury claimed impossible");
    }

    if (participant.impossible) {
        quitf(_wa, "jury supplied a valid drum but participant claimed impossible");
    }

    quitf(_ok, "valid drum with %d messages", totalMessages);
}
