#include "aoc.hpp"
using namespace std;

int main() {
    aoc::Timer t;
    auto       input = aoc::lines();

    std::unordered_map<uint64_t, uint64_t> counts;

    for (const auto &line: input) {
        const auto num = std::stoull(line);
        counts[num]++;
    }

    __uint128_t ans = 1;

    std::vector<std::pair<uint64_t, uint64_t>> data;
    for (const auto &[num, count]: counts) {
        data.emplace_back(count, num);
    }

    std::ranges::sort(data, std::greater{});

    ans *= data[0].second;
    ans *= data[1].second;
    ans *= data[2].second;

    println("Answer: {}", ans);
}
