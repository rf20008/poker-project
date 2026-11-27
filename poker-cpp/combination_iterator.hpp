#pragma once
#ifndef POKER_PROJECT_CPP_COMBINATION_ITERATOR_HPP
#define POKER_PROJECT_CPP_COMBINATION_ITERATOR_HPP

#include "hand.hpp"
#include "card.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <stdexcept>
#include <vector>

inline constexpr std::uint64_t next_combination(std::uint64_t x) noexcept {
    std::uint64_t u = x & -x;
    std::uint64_t v = u + x;
    return v + (((v ^ x) / u) >> 2);
}

class CombinationIterator {
public:
    using iterator_category = std::input_iterator_tag;
    using difference_type   = std::ptrdiff_t;
    using value_type        = Hand;
    using reference         = const Hand&;
    using pointer           = const Hand*;

    // End sentinel iterator
    CombinationIterator() noexcept : done_(true) {}

    CombinationIterator(const std::vector<Card>& cards, int k)
        : cards_(&cards), k_(k) {
        int n = static_cast<int>(cards.size());
        if (k_ < 0 || k_ > n) {
            throw std::invalid_argument("k must be between 0 and cards.size()");
        }
        if (n > 64) {
            throw std::invalid_argument("CombinationIterator with bitmask supports at most 64 cards");
        }
        if (k_ == 0) {
            mask_ = 0;
            limit_ = 1; // yield one empty Hand{} then finish
            done_ = false;
            materialize();
            return;
        }

        mask_ = (std::uint64_t{1} << k_) - 1;
        limit_ = (n == 64) ? 0 : (std::uint64_t{1} << n);
        done_ = (n == 0);
        if (!done_) {
            materialize();
        }
    }

    reference operator*() const noexcept { return current_; }
    pointer operator->() const noexcept { return &current_; }

    CombinationIterator& operator++() {
        if (done_) {
            return *this;
        }
        if (k_ == 0) {
            done_ = true;
            return *this;
        }

        mask_ = next_combination(mask_);
        // When n == 64, limit_ wraps to 0, so mask_ wrapping to 0 signals completion
        if (limit_ == 0) {
            if (mask_ == 0 || std::popcount(mask_) != k_) {
                done_ = true;
                return *this;
            }
        } else if (mask_ >= limit_) {
            done_ = true;
            return *this;
        }

        materialize();
        return *this;
    }

    void operator++(int) { ++(*this); }

    friend bool operator==(const CombinationIterator& a, const CombinationIterator& b) noexcept {
        if (a.done_ && b.done_) {
            return true;
        }
        return a.done_ == b.done_ && a.mask_ == b.mask_ && a.cards_ == b.cards_;
    }

private:
    void materialize() {
        std::vector<Card> combo;
        combo.reserve(static_cast<std::size_t>(k_));

        std::uint64_t bits = mask_;
        while (bits != 0) {
            int idx = std::countr_zero(bits);
            combo.push_back((*cards_)[static_cast<std::size_t>(idx)]);
            bits &= (bits - 1);
        }

        current_ = Hand(combo);
    }

    const std::vector<Card>* cards_ = nullptr;
    int k_ = 0;
    std::uint64_t mask_ = 0;
    std::uint64_t limit_ = 0;
    Hand current_{};
    bool done_ = true;
};

struct CombinationRange {
    const std::vector<Card>& cards;
    int k;

    CombinationIterator begin() const { return CombinationIterator(cards, k); }
    CombinationIterator end() const noexcept { return CombinationIterator{}; }
};

inline CombinationRange combinations(const std::vector<Card>& cards, int k) {
    return CombinationRange{cards, k};
}
#endif