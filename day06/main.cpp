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
        frontier = move(tmp);
    }

    return *surrounded.begin();
}

ll part2(const Graph& g, int which) {
    int NSq = g.size();
    int N = sqrt(NSq);
    unordered_map<int, pair<int,int>> positions;
    vector<int> frontier;

    for (auto& [k, v] : g) {
        if (v.size() == 2) {
            frontier.push_back(k);
            positions[k] = {0, 0};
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
                positions[neigh] = {0, i};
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
                positions[neigh] = {i, j};
                frontier[j] = neigh;
                break;
            }
        }
    }

    // now that we have all the positions...
    for (auto [k,v] : positions) {
        if (k == 1 || k == 2 || k == 3 || k == which) {
            cout << k << ' ' << v.first << "/" << v.second << endl;
        }
    }

    // TODO dodac dopasowanie, wyszlo przypadkiem dobrze bez rotacji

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