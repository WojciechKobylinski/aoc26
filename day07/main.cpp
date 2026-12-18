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
    Pt operator-(const Pt& rhs) const {
        return Pt{x - rhs.x, y - rhs.y};
    }
    Pt operator/(const int by) const {
        return Pt{x/by, y/by};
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
        Pt res = (a + b) / 2;
        memo[key] = res;
        return res;
    } else if (s.starts_with("after ")) {
        istringstream ss(s.substr(6));
        string A, B;
        ss >> A >> B;
        Pt a = calculate(A, input, memo);
        Pt b = calculate(B, input, memo);
        Pt res = b + b - a;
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

Pt part2(const Input& input) {
    unordered_map<string, Pt> memo;

    while (!memo.contains("X")) {

        size_t before = memo.size();

        for (const auto& [k, v] : input) {
            if (v.starts_with("at ")) {
                istringstream ss(v.substr(3));
                Pt p;
                char comma;
                ss >> p.x >> comma >> p.y;
                memo[k] = p;
            } else if (v.starts_with("between ")) {
                istringstream ss(v.substr(8));
                string A, B, sep;
                ss >> A >> sep >> B;
                if (memo.contains(A) && memo.contains(B)) {
                    memo.try_emplace(k, (memo[A] + memo[B])/2);
                } else if (memo.contains(k) && memo.contains(A)) {
                    memo[B] = memo[k] + (memo[k]-memo[A]);
                } else if (memo.contains(k) && memo.contains(B)) {
                    memo[A] = memo[k] + (memo[k]-memo[B]);
                }
            } else {
                istringstream ss(v);
                Pt p;
                char comma;
                string from, A;
                ss >> p.x >> comma >> p.y >> from >> A;
                if (memo.contains(A)) {
                    memo.try_emplace(k, memo[A]+p);
                } else if (memo.contains(k)) {
                    memo[A] = memo[k]-p;
                }
            }
        }



        cerr << "Known points: " << memo.size()
             << " (+" << memo.size() - before << ")\n";

        if (memo.size() == before) {
            throw runtime_error("No progress");
        }
    }
    return memo.at("X");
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
    cout << p1.x << ',' << p1.y << '\n';
    Pt p2 = part2(input);
    cout << p2.x << ',' << p2.y << '\n';
}