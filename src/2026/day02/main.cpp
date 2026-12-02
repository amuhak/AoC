#include "aoc.hpp"
using namespace std;

int main() {
    aoc::Timer t;
    auto       input = aoc::lines()[0];

    uint64_t ans = 0;

    std::string                   str = "roygbv";
    std::unordered_map<char, int> find;
    std::unordered_map<char, int> count;

    for (int i = 0; i < str.length(); i++) {
        find[str[i]] = i;
    }

    uint64_t current = 0;

    for (const auto c: input) {
        count[c]++;
    }

    for (const auto _: input) {
        for (int want = current;; want--) {
            want += 6;
            want %= 6;
            if (count[str[want]] > 0) {
                if (want == current) {
                    ans += str.size();
                } else if (want > current) {
                    ans += want - current;
                } else {
                    ans += str.size() - (current - want);
                }
                count[str[want]]--;
                current = want;
                break;
            }
        }
    }

    println("Answer: {}", ans);
}
