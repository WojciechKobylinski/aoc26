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

/** learning bitset:
ll part1(const Input& input) {
    int H = ssize(input);
    int W = ssize(input[0]);

    vector<bitset<144>> rows(H);

    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            rows[r][c] = input[r][c] == '#';
        }
    }

    ll sum = 0;

    for (int d = 1; d < min(H, W); ++d) {
        for (int r = 0; r < H-d; ++r) {
            auto przeciecie = rows[r] & rows[r+d];
            sum += (przeciecie & (przeciecie >> d)).count();
        }
    }

    return sum;
}
*/

bool isTree(const Input& input, Point p) {
    return (p.c >= 0 && p.r >= 0 &&
        p.r < ssize(input) &&
        p.c < ssize(input[p.r])) &&
input[p.r][p.c] == '#';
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