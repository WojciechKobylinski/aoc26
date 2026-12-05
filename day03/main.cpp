#include <string>
#include <iostream>
#include <vector>
#include <set>
using namespace std;

using ll = long long;
using Input = vector<string>;

struct Point {
    int r, c;

    Point operator+(const Point& p) const {
        return {r+p.r, c+p.c};
    }

    Point operator-(const Point& p) const {
        return {r-p.r, c-p.c};
    }

    Point rotate90() const {
        return {-c, r};
    }
};

bool isTree(const Input& input, Point p) {
    return (p.c >= 0 && p.r >= 0 &&
        p.r < ssize(input) &&
        p.c < ssize(input[p.r])) &&
input[p.r][p.c] == '#';
}

ll part1(const Input& input) {
    set <pair<int, int>> trees;
    ll sum = 0;
    for (auto i = 0; i < ssize(input); i++) {
        set <int> xs;
        for (auto j = 0; j < ssize(input); j++) {
            if (input[i][j] == '#') {
                for (int j2 : xs) {
                    int diff = j - j2;
                    if (trees.contains({i-diff, j}) && trees.contains({i-diff, j2})) {
                        sum++;
                    }
                }
                xs.insert(j);
                trees.insert({i, j});
            }
        }
    }
    return sum;
}

ll part2(const Input& input) {
    vector<Point> trees;
    ll sum = 0;
    for (auto i = 0; i < ssize(input); ++i) {
        for (auto j = 0; j < ssize(input[i]); ++j) {
            if (input[i][j] != '#') continue;

            Point t = {i, j};

            for (const auto& prev: trees) {
                if (prev.c >= t.c) continue;
                Point diff = t - prev;
                Point rot = diff.rotate90();

                if (isTree(input, prev + rot) && isTree(input, t + rot)) {
                    ++sum;
                }
            }
            trees.push_back(t);
        }
    }
    return sum;
}

int main() {
    Input input;
    string line;

    while (getline(cin, line))
        input.push_back(line);

    cout << part1(input) << '\n';
    cout << part2(input) << '\n';
}