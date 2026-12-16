#include <string>
#include <iostream>
#include <sstream>
#include <unordered_map>
using namespace std;

using ll = long long;
using Input = unordered_map<string, string>;

struct Pt {
    int x, y;
    Pt operator+(const Pt& rhs) const {
        return Pt{x + rhs.x, y + rhs.y};
    }
};

Pt calculate(string key, const Input& input, unordered_map<string, Pt>& memo) {
    if (memo.find(key) != memo.end()) { return memo[key]; }
    const string& s = input.at(key);
    if (s.starts_with("at ")) {
        istringstream ss(s.substr(3));
        int x, y;
        char comma;
        ss >> x >> comma >> y;
        Pt p = {x, y};
        memo[key] = p;
        return p;
    } else if (s.starts_with("between ")) {
        istringstream ss(s.substr(8));
        string A, B;
        string sep;
        ss >> A >> sep >> B;
        Pt a = calculate(A, input, memo);
        Pt b = calculate(B, input, memo);
        Pt res = Pt{(a.x+b.x)/2, (a.y + b.y)/2};
        memo[key] = res;
        return res;
    } else {
        istringstream ss(s);
        int dx,dy;
        char comma;
        string from, X;
        ss >> dx >> comma >> dy >> from >> X;
        Pt p = {dx, dy};
        Pt other = calculate(X, input, memo);
        Pt res = p+other;
        memo[key] = res;
        return res;
    }
}

Pt part1(const Input& input) {
    unordered_map<string, Pt> memo;
    return calculate("SHOVEL", input, memo);
}

ll part2(const Input& input) {
    return 0;
}

int main() {
    Input input;
    string line;

    while (getline(cin, line)) {
        auto pos = line.find(" is ");
        if (pos == string::npos) {
            continue;
        }
        input[line.substr(0, pos)] = line.substr(pos + 4);
    }

    Pt p1 = part1(input);
    cout << p1.x << "," << p1.y << '\n';
    cout << part2(input) << '\n';
}