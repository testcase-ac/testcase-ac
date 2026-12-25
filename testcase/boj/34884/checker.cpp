#include "testlib.h"

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

using namespace std;

const int N = 150000;
const long long TARGET_SWEETNESS = 1500000000000000LL;

string int128ToString(__int128 value) {
    if (value == 0) {
        return "0";
    }
    bool negative = value < 0;
    unsigned __int128 absVal = negative
        ? static_cast<unsigned __int128>(-(value + 1)) + 1
        : static_cast<unsigned __int128>(value);
    string digits;
    while (absVal > 0) {
        digits.push_back(static_cast<char>('0' + static_cast<int>(absVal % 10)));
        absVal /= 10;
    }
    if (negative) {
        digits.push_back('-');
    }
    reverse(digits.begin(), digits.end());
    return digits;
}

__int128 readAndComputeSweetness(InStream& stream) {
    vector<int> p(N);
    vector<uint8_t> seen(N + 1, 0);

    for (int i = 0; i < N; ++i) {
        int val = stream.readInt(1, N, format("P[%d]", i + 1));
        if (seen[val]) {
            stream.quitf(_wa, "duplicate value %d at position %d", val, i + 1);
        }
        seen[val] = 1;
        p[i] = val;
    }

    if (!stream.seekEof()) {
        stream.quitf(_wa, "extra output after %d integers", N);
    }

    vector<int> leftGreater(N, -1);
    vector<int> rightGreater(N, N);
    vector<int> st;
    st.reserve(N);

    for (int i = 0; i < N; ++i) {
        while (!st.empty() && p[st.back()] < p[i]) {
            rightGreater[st.back()] = i;
            st.pop_back();
        }
        if (!st.empty()) {
            leftGreater[i] = st.back();
        }
        st.push_back(i);
    }

    __int128 sweetness = 0;
    for (int i = 0; i < N; ++i) {
        __int128 leftCount = i - leftGreater[i];
        __int128 rightCount = rightGreater[i] - i;
        sweetness += static_cast<__int128>(p[i]) * leftCount * rightCount;
    }

    if (sweetness < static_cast<__int128>(TARGET_SWEETNESS)) {
        stream.quitf(
            _wa,
            "sweetness %s is less than required %lld",
            int128ToString(sweetness).c_str(),
            TARGET_SWEETNESS);
    }

    return sweetness;
}

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    readAndComputeSweetness(ans);
    __int128 participantSweetness = readAndComputeSweetness(ouf);

    quitf(
        _ok,
        "valid permutation with sweetness %s",
        int128ToString(participantSweetness).c_str());
}
