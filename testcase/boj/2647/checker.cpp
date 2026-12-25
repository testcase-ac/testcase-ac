#include "testlib.h"
#include <algorithm>
#include <string>
#include <vector>

using namespace std;

int two_n;
int n;
string colors;

struct Frame {
    int a;
    int b;
    int max_child_height;
};

struct Answer {
    long long total_length;
};

Answer readAns(InStream& stream) {
    long long claimed_total = stream.readLong(0LL, 1000000LL, "total length");

    vector<pair<int, int>> pairs(n);
    vector<int> used(two_n + 1, 0);
    int prev_a = 0;

    for (int i = 0; i < n; ++i) {
        int a = stream.readInt(1, two_n, format("pair[%d].left", i + 1).c_str());
        int b = stream.readInt(1, two_n, format("pair[%d].right", i + 1).c_str());

        if (a >= b) {
            stream.quitf(_wa, "pair %d has left=%d >= right=%d", i + 1, a, b);
        }
        if (a <= prev_a) {
            stream.quitf(_wa, "pair %d left endpoint %d is not strictly greater than previous %d",
                         i + 1, a, prev_a);
        }
        prev_a = a;

        if (used[a]) {
            stream.quitf(_wa, "point %d is used more than once (at pair %d)", a, i + 1);
        }
        used[a] = 1;
        if (used[b]) {
            stream.quitf(_wa, "point %d is used more than once (at pair %d)", b, i + 1);
        }
        used[b] = 1;

        if (colors[a - 1] == colors[b - 1]) {
            stream.quitf(_wa, "pair %d connects points %d and %d of the same color '%c'",
                         i + 1, a, b, colors[a - 1]);
        }

        pairs[i] = {a, b};
    }

    if (!stream.seekEof()) {
        stream.quitf(_wa, "extra output after %d pairs", n);
    }

    vector<Frame> st;
    long long computed_total = 0;

    auto pop_frame = [&]() {
        Frame f = st.back();
        st.pop_back();
        int h = f.max_child_height + 1;
        computed_total += (long long)(f.b - f.a) + 2LL * h;
        if (!st.empty()) {
            st.back().max_child_height = max(st.back().max_child_height, h);
        }
    };

    for (int i = 0; i < n; ++i) {
        int a = pairs[i].first;
        int b = pairs[i].second;
        while (!st.empty() && st.back().b < a) {
            pop_frame();
        }
        if (!st.empty() && b > st.back().b) {
            stream.quitf(_wa, "pairs (%d, %d) and (%d, %d) cross each other",
                         st.back().a, st.back().b, a, b);
        }
        st.push_back({a, b, 0});
    }
    while (!st.empty()) {
        pop_frame();
    }

    if (claimed_total != computed_total) {
        stream.quitf(_wa, "claimed total length %lld does not match computed length %lld",
                     claimed_total, computed_total);
    }

    return {computed_total};
}

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    two_n = inf.readInt(2, 100, "2n");
    n = two_n / 2;
    colors = inf.readToken("[01]{2,100}", "s");

    Answer jury = readAns(ans);
    Answer part = readAns(ouf);

    if (part.total_length > jury.total_length) {
        quitf(_wa, "not optimal: jury=%lld participant=%lld",
              jury.total_length, part.total_length);
    }
    if (part.total_length < jury.total_length) {
        quitf(_fail, "participant found shorter valid pairing: jury=%lld participant=%lld",
              jury.total_length, part.total_length);
    }

    quitf(_ok, "valid optimal pairing with total length %lld", part.total_length);
}
