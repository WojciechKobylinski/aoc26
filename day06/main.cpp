#include <string>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <sstream>
#include <set>
using namespace std;

using ll = long long;
using Graph = unordered_map<int, vector<int>>;

vector<string> split(const string& s, char delim) {
    vector<string> v;
    stringstream ss(s);
    string tmp;
    while (getline(ss, tmp, delim)) {
        v.push_back(tmp);
    }
    return v;
}

ll part1(const Graph& g) {
    set<int> surrounded;
    set<int> toerase;

    for (auto& [k, v] : g) {
        if (v.size() == 4) {
            surrounded.insert(k);
        } else {
            toerase.insert(k);
        }
    }

    while (surrounded.size() > 1) {
        set<int> tmp;
        for (int x : toerase) {
            for (int y : g.at(x)) {
                if (surrounded.find(y) != surrounded.end()) {
                    tmp.insert(y);
                    surrounded.erase(y);
                }
            }
        }
        toerase = tmp;
    }

    return *surrounded.begin();
}

ll part2(const Graph& g) {
    return 0;
}

int main() {
    string line;
    Graph g;

    while (std::getline(cin, line)) {
        auto fromAndTo = split(line, '-');
        auto from = stoi(fromAndTo.at(0));
        for (const auto& dest : split(fromAndTo.at(1), ',')) {
            int to = stoi(dest);
            g[from].push_back(to);
            g[to].push_back(from);
        }
    }

    cout << part1(g) << '\n';
    cout << part2(g) << '\n';
}