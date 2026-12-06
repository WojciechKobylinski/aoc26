#include <string>
#include <iostream>
#include <vector>
#include <numeric>
#include <iterator>
using namespace std;

using ll = long long;
using Input = vector<string>;

bool check(const string& line, string& pattern) {
    for (int i = 0, j = 0; i < ssize(line); ++i, j = (j+1)%pattern.size()) {
        if (pattern[j] == '?') {
            pattern[j] = line[i];
        } else {
            if (pattern[j] != line[i] && line[i] != '?') {
                return false;
            }
        }
    }
    return true;
}

ll part1(const Input& input) {
    ll sum = 0;
    for (const auto& line : input) {
        for (int i = 1; i <= ssize(line); ++i) {
            string pattern = line.substr(0,i);
            if (check(line, pattern)) {
                sum += pattern.size();
                break;
            };
        }
    }
    return sum;
}

ll part2(const Input& input) {
    string all = accumulate(input.begin(), input.end(), string(""));
    for (int i = 1; i <= ssize(all); ++i) {
        string pattern = all.substr(0,i);
        if (check(all, pattern)) {
            return pattern.size();
        };
    }
    return 0;
}

int main() {
    Input input;
    string line;

    while (getline(cin, line))
        input.push_back(line);

    cout << part1(input) << '\n';
    cout << part2(input) << '\n';
}