#include <string>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

using ll = long long;
using Input = vector<string>;
using Pary = vector<pair<ll, ll>>;

Pary zlicz(const Input& input) {
    unordered_map<ll, ll> freq;
    for (const auto& line : input) {
        freq[stoll(line)]++;
    }

    vector<pair<ll, ll>> pary(freq.begin(), freq.end());

    sort(pary.begin(), pary.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });

    return pary;
}

ll part1(const Pary& pary) {
    return pary[0].first * pary[1].first * pary[2].first;
}

ll part2(const Pary& pary) {
    auto ILE = pary.size();
    return pary[ILE-1].first * pary[ILE-2].first * pary[ILE-3].first;
}

int main() {
    Input input;
    string line;

    while (getline(cin, line))
        input.push_back(line);

    Pary pary = zlicz(input);

    cout << part1(pary) << '\n';
    cout << part2(pary) << '\n';
}