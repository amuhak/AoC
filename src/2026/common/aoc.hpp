#pragma once

#if defined(__clang__) && defined(__STDCPP_BFLOAT16_T__) && !defined(__BFLT16_DIG__)
#undef __STDCPP_BFLOAT16_T__
#endif

#include <bits/stdc++.h>

namespace aoc {

    inline std::string read(const char *path = AOC_INPUT) {
        std::ifstream in(path);
        if (!in)
            throw std::runtime_error(std::string("can't open ") + path);
        std::stringstream ss;
        ss << in.rdbuf();
        return ss.str();
    }

    inline std::vector<std::string> lines(const char *path = AOC_INPUT) {
        std::ifstream in(path);
        if (!in)
            throw std::runtime_error(std::string("can't open ") + path);
        std::vector<std::string> out;
        for (std::string line; std::getline(in, line);) {
            if (!line.empty() && line.back() == '\r')
                line.pop_back();
            out.push_back(std::move(line));
        }
        return out;
    }

    struct Timer {
        std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
        ~Timer() {
            std::chrono::duration<double, std::milli> ms = std::chrono::steady_clock::now() - start;
            std::println("Time: {:.3f} ms", ms.count());
        }
    };

} // namespace aoc
