#include <string>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <sstream>
#include <unordered_set>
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
    unordered_set<int> surrounded;
    vector<int> frontier;

    for (auto& [k, v] : g) {
        if (v.size() == 4) {
            surrounded.insert(k);
        } else {
            frontier.push_back(k);
        }
    }

    while (surrounded.size() > 1) {
        vector<int> tmp;
        for (int x : frontier) {
            for (int y : g.at(x)) {
                if (surrounded.erase(y)) {
                    tmp.push_back(y);
                }
            }
        }
        frontier = std::move(tmp);
    }

    return *surrounded.begin();
}

struct P {
    int x,y;
    P operator+(P p) const {
        return {x+p.x,y+p.y};
    }
    P operator-(P p) const {
        return {x-p.x,y-p.y};
    }
    bool operator==(const P& p) const {
        return x == p.x && y == p.y;
    }
 };

P rot90(P p) {
    return P{-p.y, p.x};
}

P rotated(bool symmetric, P p, int times) {
    P result = symmetric ? P{-p.x, p.y} : p;
    for (int i = 0; i < times; i++) { result = rot90(result); }
    return result;
}

P part2(const Graph& g, unordered_map<int, P> realPositions, int which) {
    int NSq = g.size();
    int N = sqrt(NSq);
    unordered_map<int, P> positions;
    vector<int> frontier;

    for (auto& [k, v] : g) {
        if (v.size() == 2) {
            frontier.push_back(k);
            positions[k] = P{0, 0};
            break;
        }
    }

    // first row is different
    for (int i=1; i<N; i++) {
        int prev = frontier.back();
        for (auto neigh : g.at(prev)) {
            if (positions.contains(neigh)) continue;
            if (g.at(neigh).size() <= 3) {
                frontier.push_back(neigh);
                positions[neigh] = P{0, i};
                break;
            }
        }
    }

    // all other rows are the same
    for (int i=1; i<N; i++) {
        for (int j=0; j<N; j++) {
            int prev = frontier[j];
            for (auto neigh : g.at(prev)) {
                if (positions.count(neigh)) continue;
                positions[neigh] = P{i, j};
                frontier[j] = neigh;
                break;
            }
        }
    }

    for (bool sym : {false, true}) {
        for (int i=0; i<4; i++) {

            P p1 = rotated(sym, positions[1], i);
            P p2 = rotated(sym, positions[2], i);
            P p3 = rotated(sym, positions[3], i);

            P d = {realPositions[1]- p1};
            if (p2 + d != realPositions[2]) continue;
            if (p3 + d != realPositions[3]) continue;

            P p = rotated(sym, positions[which], i);
            return p+d;
        }
    }
    return P{0,0};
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
    unordered_map<int, P> positions;

    positions.insert({1, {47,30}});
    positions.insert({2, {29,59}});
    positions.insert({3, {56,35}});
    P result = part2(g, positions, 2026);
    cout << result.x << "," << result.y << '\n';
}