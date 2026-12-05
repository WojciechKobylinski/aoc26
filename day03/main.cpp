#include <string>
#include <iostream>
#include <vector>
#include <set>
using namespace std;

using ll = long long;
using Input = vector<string>;

ll part1(const Input& input) {
    set <pair<int, int>> trees;
    ll sum = 0;
    for (auto i = 0; i < input.size(); i++) {
        set <int> xs;
        for (auto j = 0; j < input[i].size(); j++) {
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
    set <pair<int, int>> trees;
    ll sum = 0;
    for (auto i = 0; i < input.size(); i++) {
        for (auto j = 0; j < input[i].size(); j++) {
            if (input[i][j] == '#') {
                for (auto [i2, j2]: trees) {
                    int di = i - i2;
                    int dj = j - j2;
                    if (dj > 0) { // also di >= 0, initial pair only in top left quadrant
                        if (trees.contains({i-di-dj, j-dj+di}) && trees.contains({i-dj, j+di})) {
                            sum++;
                        }
                    }
                }
                trees.insert({i, j});
            }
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