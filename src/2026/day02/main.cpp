#include "aoc.hpp"
using namespace std;

int main() {
    aoc::Timer t;
    auto       input = aoc::lines()[0];

    uint64_t ans = 0;

    std::string                   str = "roygbv";
    std::unordered_map<char, int> find;

    for (int i = 0; i < str.length(); i++) {
        find[str[i]] = i;
    }

    uint64_t current = 0;

    for (const auto c : input) {
        auto num = find[c];
        if (num == current) {
            ans += str.size();
        } else if (num > current) {
            ans += num - current;
            current = num;
        } else {
            ans += str.size() - (current - num);
            current = num;
        }
    }

    println("Answer: {}", ans);
}
