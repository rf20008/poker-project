#pragma once
#ifndef POKER_PROJECT_POKER_CPP_MAKE_BARS_HPP
#define POKER_PROJECT_POKER_CPP_MAKE_BARS_HPP

#include <cstdint>
#include <indicators/progress_bar.hpp>
#include <stdexcept>
constexpr std::uint64_t n_choose_k(int n, int k) {
    if (n < 0 || k < 0 || k > n) {
        throw std::invalid_argument("n_choose_k requires 0 <= k <= n");
    }

    int r = std::min(k, n - k);
    std::uint64_t result = 1;

    for (int i = 1; i <= r; ++i) {
        // Divide cleanly because the product of any i consecutive integers is divisible by i!
        result = (result * static_cast<std::uint64_t>(n - r + i)) / static_cast<std::uint64_t>(i);
    }

    return result;
}
indicators::ProgressBar make_hand_bar(std::size_t num_hands) {
    return indicators::ProgressBar{
        indicators::option::BarWidth{40},
        indicators::option::Start{"["},
        indicators::option::Fill{"="},
        indicators::option::Lead{">"},
        indicators::option::Remainder{" "},
        indicators::option::End{"]"},
        indicators::option::ShowElapsedTime{true},
        indicators::option::ShowRemainingTime{true},
        indicators::option::PostfixText{"0 / " + std::to_string(num_hands) + " hands"},
        indicators::option::MaxProgress{num_hands}
    };
}
#endif