#include <string>
#include <unordered_map>
#include <iostream>
#include <vector>
using namespace std;

using ll = long long;
using Input = vector<int>;

const string COLORS = "roygbv";
constexpr int NCOLOR = 6;

ll part1(const Input& input) {
    int last = 0;
    ll sum = 0;

    for (int x : input) {
        int diff = (x - last) % NCOLOR;
        if (diff <= 0) sum += NCOLOR + diff;
        else sum += diff;
        last = x;
    }
    return sum;
}

ll part2(const Input& input) {
    int ostatniKolor = NCOLOR;

    for (int c : input) {
        if (c != 0)
            ostatniKolor = min(ostatniKolor, c);
    }

    ll maximum = NCOLOR * input.size();
    ll strata = NCOLOR - ostatniKolor;

    return maximum - strata;
}

int main() {
    Input input;
    char c;

    while (cin >> c)
        input.push_back(COLORS.find(c));

    cout << part1(input) << '\n';
    cout << part2(input) << '\n';
}