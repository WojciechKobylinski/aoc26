#include <string>
#include <iostream>
#include <vector>
#include <queue>
#include <set>
#include <algorithm>
#include <numeric>
using namespace std;

using ll = long long;

enum class OpType {
    NUM, MUL, DIV, SWAP, OCT, BKSP
};

struct Op {
    OpType type;
    int a=0, b=0;
};

using Input = vector<Op>;

Op parse(const string& s) {
    if (s == "bksp") return {OpType::BKSP};
    if (s == "oct") return {OpType::OCT};
    if (s.front() == '*') return {OpType::MUL, stoi(s.substr(1))};
    if (s.front() == '/') return {OpType::DIV, stoi(s.substr(1))};
    if (auto sep = s.find("->"); sep != string::npos)
        return {OpType::SWAP, stoi(s.substr(0, sep)), stoi(s.substr(sep+2))};
    return {OpType::NUM, stoi(s)};
}

struct State {
    int val, depth;
};

int oct(int val) {
    if (val == 0) return 0;
    int rest = val % 8;
    return 10 * oct(val/8) + rest;
}

int swap(int val, int a, int b) {
    string s = to_string(val);
    replace(s.begin(), s.end(), '0'+a, '0'+b);
    return stoi(s);
}

int use(Op op, int val) {
    switch (op.type) {
        case OpType::NUM:  return val*10 + op.a;
        case OpType::MUL:  return val*op.a;
        case OpType::DIV:  return val/op.a;
        case OpType::SWAP: return swap(val, op.a, op.b);
        case OpType::OCT:  return oct(val);
        case OpType::BKSP: return val / 10;
    }
}

ll part1(const Input& input) {
    queue<State> q;
    set<int> visited;

    q.push({0, 0});

    while (!q.empty()) {
        auto [val, depth] = q.front(); q.pop();
        if (depth <= 2) {
            for (auto op : input) {
                int next = use(op, val);
                if (!visited.count(next)) {
                    visited.insert(next);
                    q.push({next, depth + 1});
                }
            }
        }
    }

    ll sum = 0;
    for (auto x : visited) {
        sum += x;
    }
    return sum;
}

ll part2(const Input& input) {
    queue<int> q;
    set<int> visited;

    q.push(0);

    while (!q.empty()) {
        int val = q.front(); q.pop();
        for (auto op : input) {
            int next = use(op, val);
            if (!visited.count(next) && next <= 9999) {
                visited.insert(next);
                q.push(next);
            }
        }
    }

    ll sum = 0;
    for (auto x : visited) {
        sum += x;
    }
    return sum;
}

int main() {
    Input input;
    string token;

    while (cin >> token) {
        input.push_back(parse(token.substr(1, token.size()-2)));
    }

    cout << part1(input) << '\n';
    cout << part2(input) << '\n';
}