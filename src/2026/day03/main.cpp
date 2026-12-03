#include "aoc.hpp"

bool is_valid_coordinate(const std::vector<std::vector<bool>> &grid, int x, int y) {
    return x >= 0 && x < grid.size() && y >= 0 && y < grid[0].size();
}

bool is_square(const std::vector<std::vector<bool>> &grid, int x, int y, int size) {
    if (!is_valid_coordinate(grid, x, y) || !grid[x][y]) {
        return false;
    }
    if (!is_valid_coordinate(grid, x + size, y + size) || !grid[x + size][y + size]) {
        return false;
    }
    if (!is_valid_coordinate(grid, x + size, y) || !grid[x + size][y]) {
        return false;
    }
    if (!is_valid_coordinate(grid, x, y + size) || !grid[x][y + size]) {
        return false;
    }

    return true;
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

    for (int x = 0; x < grid.size(); ++x) {
        for (int y = 0; y < grid[0].size(); ++y) {
            for (int size = 1; size <= std::min(grid.size() - x, grid[0].size() - y); ++size) {
                if (is_square(grid, x, y, size)) {
                    ans++;
                }
            }
        }
    }

    std::println("Answer: {}", ans);
}
