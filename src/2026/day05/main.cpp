#include "aoc.hpp"
using namespace std;

class Button {
public:
    virtual ~Button()                                         = default;
    virtual std::string apply(const std::string &input) const = 0;
};


class Append : public Button {
public:
    long long a = 0;
    explicit Append(long long a = 0) : a(a) {
    }

    std::string apply(const std::string &input) const override {
        if (input == "0") {
            return std::to_string(a);
        }
        return input + std::to_string(a);
    }
};

class Multiply : public Button {
public:
    long long a = 0;
    explicit Multiply(long long a = 0) : a(a) {
    }

    std::string apply(const std::string &input) const override {
        return std::to_string(std::stoll(input) * a);
    }
};

class Divide : public Button {
public:
    long long a = 1;
    explicit Divide(long long a = 1) : a(a) {
    }

    std::string apply(const std::string &input) const override {
        return std::to_string(std::stoll(input) / a);
    }
};

class Replace : public Button {
public:
    std::string a;
    std::string b;
    Replace(std::string a, std::string b) : a(std::move(a)), b(std::move(b)) {
    }

    std::string apply(const std::string &input) const override {
        std::string out = input;
        size_t      pos = 0;
        while ((pos = out.find(a, pos)) != std::string::npos) {
            out.replace(pos, a.size(), b);
            pos += b.size();
        }
        size_t first_nonzero = out.find_first_not_of('0');
        return (first_nonzero == std::string::npos) ? "0" : out.substr(first_nonzero);
    }
};

class Octal : public Button {
public:
    std::string apply(const std::string &input) const override {
        return std::format("{:o}", std::stoll(input));
    }
};

class Backspace : public Button {
public:
    std::string apply(const std::string &input) const override {
        return input.size() <= 1 ? "0" : input.substr(0, input.size() - 1);
    }
};

int main() {
    aoc::Timer t;

    unsigned long long ans = 0;

    std::array<Button *, 9> buttons = // redacted

    std::unordered_set<unsigned long long> seen;

    for (auto a: buttons) {
        for (auto b: buttons) {
            for (auto c: buttons) {
                auto num_s = a->apply(b->apply(c->apply("0")));
                seen.insert(std::stoull(num_s));
            }
        }
    }

    for (const auto &num: seen) {
        ans += num;
    }

    println("Answer: {}", ans);
}
