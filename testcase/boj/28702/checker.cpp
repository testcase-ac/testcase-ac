#include "testlib.h"
#include <string>

using namespace std;

bool isValidFizzBuzzToken(const string& token) {
    if (token == "FizzBuzz" || token == "Fizz" || token == "Buzz") {
        return true;
    }
    if (token.empty() || token[0] < '1' || token[0] > '9' || token.size() > 10) {
        return false;
    }
    for (char c : token) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    return true;
}

string readAnswer(InStream& stream) {
    string token = stream.readToken();
    if (!isValidFizzBuzzToken(token)) {
        stream.quitf(_wa, "invalid FizzBuzz output token: '%s'", token.c_str());
    }
    if (!stream.seekEof()) {
        stream.quitf(_wa, "extra output after answer token '%s'", token.c_str());
    }
    return token;
}

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    string jury = readAnswer(ans);
    string part = readAnswer(ouf);

    if (part != jury) {
        quitf(_wa, "expected '%s', found '%s'", jury.c_str(), part.c_str());
    }

    quitf(_ok, "matched '%s'", part.c_str());
}
