// We need to rewrite the counting logic in C++, because counting community cards is too hard
#pragma once
#ifndef POKER_CPP_CARD
#define POKER_CPP_CARD
#include <string_view>
#include <string>
inline constexpr std::string_view SUIT_NAMES[4] = {
    "CLUB", "DIAMOND", "HEART", "SPADE"
};

inline constexpr std::string_view RANK_NAMES[15] = {
    "-", "-", "TWO", "THREE", "FOUR", "FIVE", "SIX", "SEVEN", "EIGHT", "NINE", "TEN", "JACK", "QUEEN", "KING", "ACE"
};
inline constexpr int NUM_RANKS = 13;
inline constexpr int NUM_SUITS = 4;
enum class Suit : int{
    CLUB = 0,
    DIAMOND = 1,
    HEART = 2,
    SPADE = 3
};

enum class Rank : int {
    TWO = 2,
    THREE = 3,
    FOUR = 4,
    FIVE = 5,
    SIX = 6,
    SEVEN = 7,
    EIGHT = 8,
    NINE = 9,
    TEN = 10,
    JACK = 11,
    QUEEN = 12,
    KING = 13,
    ACE = 14
};

struct Card {
    Suit suit;
    Rank rank;
    constexpr Card() : Card(0) {}
    constexpr Card(int u) : suit(Suit(u%4)), rank(Rank(2+(u/4))) {}
    constexpr Card(Suit suit, Rank rank) : suit(suit), rank(rank) {}
    std::string to_string() const {
        const auto rank_idx = static_cast<int>(rank);
        const auto suit_idx = static_cast<int>(suit);
        return std::string("This is a ") +
               std::string(RANK_NAMES[rank_idx]) +
               " of " +
               std::string(SUIT_NAMES[suit_idx]) +
               " .";
    }
    constexpr int get_num() const {
        int Ranknum = static_cast<int>(rank)-2;
        return 4*Ranknum + static_cast<int>(suit);
    }
    constexpr bool operator==(const Card& other) const {
        return suit==other.suit&&rank==other.rank;
    }

};
#endif