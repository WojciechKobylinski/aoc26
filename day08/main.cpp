#include <string>
#include <iostream>
#include <vector>
using namespace std;

struct Input {
    string seed;
    int start, length;
};

using ll = long long;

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

string part2(const Input& input) {
    // input.start += 100000000000000
    return "hmm";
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