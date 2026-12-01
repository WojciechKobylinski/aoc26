#include <string>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <map>
#include <algorithm>
using namespace std;

using ll = long long;
using Input = vector<string>;

ll part1(const Input& input) {
    map<ll, ll> freq;
    for (const auto& line : input) {
        ll x = stoll(line.c_str());
        if (freq.find(x) != freq.end()) {
            freq[x]++;
        } else {
            freq[x] = 1;
        }
    }

    vector<pair<ll, ll>> pary(freq.begin(), freq.end());

    sort(pary.begin(), pary.end(), [](const pair<ll, ll>& a, const pair<ll, ll>& b) {
        return a.second > b.second;
    });

    return pary[0].first * pary[1].first * pary[2].first;
}

ll part2(const Input& input) {
    map<ll, ll> freq;
    for (const auto& line : input) {
        ll x = stoll(line.c_str());
        if (freq.find(x) != freq.end()) {
            freq[x]++;
        } else {
            freq[x] = 1;
        }
    }

    vector<pair<ll, ll>> pary(freq.begin(), freq.end());

    sort(pary.begin(), pary.end(), [](const pair<ll, ll>& a, const pair<ll, ll>& b) {
        return a.second > b.second;
    });

    int ILE = pary.size();

    return pary[ILE-1].first * pary[ILE-2].first * pary[ILE-3].first;
}

int main() {
    Input input;
    string line;

    while (getline(cin, line))
        input.push_back(line);

    cout << part1(input) << endl;
    cout << part2(input) << endl;
}