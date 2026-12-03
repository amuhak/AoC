#include "aoc.hpp"

bool is_valid_coordinate(const std::vector<std::vector<bool>> &grid, int x, int y) {
    return x >= 0 && x < grid.size() && y >= 0 && y < grid[0].size();
}

int is_square(const std::vector<std::vector<bool>> &grid, int x, int y, int size) {
    if (!is_valid_coordinate(grid, x, y) || !grid[x][y]) {
        return 0;
    }
    int ans = 0;
    for (int i = 0; i < size; ++i) {
        bool flag = true;
        for (const auto [dx, dy]:
             std::array<std::pair<int, int>, 3>{{{i, size - i},
                                                 {i + (size - i), (size - i) - i},
                                                 {(i + (size - i)) - (i), ((size - i) - i) - (size - i)}}}) {
            if (!is_valid_coordinate(grid, x + dx, y + dy) || !grid[x + dx][y + dy]) {
                flag = false;
                break;
            }
        }
        if (flag) {
            ans++;
        }
    }

    return ans;
}

int main() {
    aoc::Timer                     t;
    auto                           input = aoc::lines();
    std::vector<std::vector<bool>> grid;
    long long                      ans = 0;
    for (const auto &line: input) {
        grid.emplace_back();
        for (const auto &c: line) {
            grid.back().push_back(c == '#');
        }
    }

#pragma omp parallel for collapse(2) reduction(+ : ans) schedule(dynamic) num_threads(8)
    for (int x = 0; x < grid.size(); ++x) {
        for (int y = 0; y < grid[0].size(); ++y) {
            for (int size = 1; size <= grid.size(); ++size) {
                ans += is_square(grid, x, y, size);
            }
        }
    }

    std::println("Answer: {}", ans);
}
