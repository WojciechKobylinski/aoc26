#include <string>
#include <iostream>
#include <vector>
using namespace std;

using ll = long long;

struct Input {
    string seed;
    ll start, length;
};

string part1(const Input& input) {
    string ALL = input.seed;
    int target = input.start + input.length - 1;
    ALL.reserve(target);
    int from = 0;
    int to = 0;
    while (ALL.size() < target) {
        for (int i = to; i >= from && ALL.size() < target; i--) {
            ALL.push_back(ALL[i]);
        }
        from += 1;
        to += 2;
    }
    return ALL.substr(input.start-1, input.length);
}

char decode (ll i, const string& seed) {
    if (i <= seed.length()) {
        return seed[i-1];
    }

    // solving len(step) = len(seed) + step*(step+1)/2
    ll step = ceil((sqrt(1 + 8*(i - seed.length())) - 1) / 2);

    ll next = 2*step + seed.length() + step*(step-1)/2 - i;

    return decode(next, seed);
}

string part2(const Input& input) {
    ll start = input.start + 100000000000000LL;

    string result = "";
    for (ll i = start; i < start + input.length; i++) {
        result.push_back(decode(i, input.seed));
    }
    return result;
}

int main() {
    Input input;
    string line;

    getline(cin, line);
    input.seed = line.substr(6);
    getline(cin, line);
    input.start = stoi(line.substr(16));
    getline(cin, line);
    input.length = stoi(line.substr(17));

    cout << part1(input) << '\n';
    cout << part2(input) << '\n';
}