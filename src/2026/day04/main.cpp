#include "aoc.hpp"
using namespace std;

int count(std::string s) {
    for (size_t i = 1; i <= s.size(); i++) {
        bool flag = true;

        std::vector<char> pattern(i);
        for (size_t j = 0; j < s.size();) {
            for (size_t k = 0; k < i && j < s.size(); k++, j++) {
                if (s[j] != '?' && pattern[k] != '?' && pattern[k] != '\0' && s[j] != pattern[k]) {
                    flag = false;
                    break;
                }
                if (s[j] == '?' && pattern[k] != '\0') {
                    continue;
                }
                pattern[k] = s[j];
            }
            if (!flag) {
                break;
            }
        }
        if (flag) {
            return i;
        }
    }
    return -1;
}

int main() {
    aoc::Timer t;
    auto       input = aoc::lines();
    std::string barcode;
    for (const auto &line: input) {
        barcode += line;
    }

    long long ans = count(barcode);

    println("Answer: {}", ans);
}
