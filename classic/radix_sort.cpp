#include <algorithm>
#include <array>
#include <cassert>
#include <numeric>
#include <print>
#include <random>
#include <ranges>
#include <vector>

constinit const int LENGTH = 18;
constinit const int DATA_SIZE = 1000;
constinit const std::array<int64_t, LENGTH> factor10 = []() {
    std::array<int64_t, LENGTH> ret;
    ret[0] = 1;
    for (int i = 1; i < LENGTH; ++i)
        ret[i] = 10 * ret[i - 1];
    return ret;
}();

const auto rand_in_range = [](const int64_t ubound){std::random_device seed;std::mt19937 gen{seed()};std::uniform_int_distribution<int64_t> dist(0,ubound-1);return dist(gen);};

static std::vector<int64_t> counting_sort(const std::vector<int64_t>& data, const int pos) {
    assert(0 <= pos && pos < LENGTH);
    const auto digit_factor = factor10[pos];

    std::vector<int> counts(10, 0);
    for (const auto n : data)
        ++counts[n / digit_factor % 10];

    std::inclusive_scan(counts.begin(), counts.end(), counts.begin());

    std::vector<int64_t> ret(data.size());
    for (const auto n : std::ranges::reverse_view(data)) {
        const auto d = n / digit_factor % 10;
        const int p = --counts[d];
        ret[p] = n;
    }

    return ret;
}

int main(int, char**) {
    const int64_t maxval = factor10.back();
    std::vector<int64_t> data(DATA_SIZE);
    for (auto& d : data)
        d = rand_in_range(maxval);

    for (int i = 0; i < LENGTH; ++i)
        data = counting_sort(data, i);

    assert(std::ranges::is_sorted(data));

    for (const auto n : data)
        std::println("{}", n);
}

/*
clang++.exe -Wall -Wextra -g -O0 -std=c++23 radix_sort.cpp -o radix_sort.exe
*/