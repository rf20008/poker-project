#pragma once
#ifndef POKER_HAND_CPP
#define POKER_HAND_CPP
#include "card.hpp"
#include <string_view>
#include <vector>
#include <algorithm>
#include <utility>
#include <array>
inline constexpr int HAND_SIZE = 5;
struct HandRank {
    std::string_view hand_name;
    double value;
    constexpr HandRank(const char* hand_name, double value) : hand_name(hand_name), value(value) {}
};
inline constexpr HandRank HIGH_CARD("High Card", 0);
inline constexpr HandRank ONE_PAIR("One Pair", 1);
inline constexpr HandRank TWO_PAIRS("Two Pairs", 2);
inline constexpr HandRank THREE_OF_A_KIND("Three of a Kind", 3);
inline constexpr HandRank STRAIGHT("Straight", 4);
inline constexpr HandRank FLUSH("Flush", 5);
inline constexpr HandRank FULL_HOUSE("Full House", 6);
inline constexpr HandRank FOUR_OF_A_KIND("Four of a Kind", 7);
inline constexpr HandRank STRAIGHT_FLUSH("Straight Flush", 8);
inline constexpr HandRank ROYAL_FLUSH("Royal Flush", 9);
inline const std::vector<size_t> TWO_PAIR_FREQ_PATTERN = {2,2,1};

struct Hand {
    private:
        std::vector<Card> cards;
        Rank highestRank;
        std::array<size_t, NUM_RANKS> rankCounter;

        Rank lowestRank;
        bool is_straight() const {
            std::vector<Rank> unique_vals = getUniqueRanks();
            if (unique_vals.size() != HAND_SIZE) return false;
            if (static_cast<int>(highestRank) - static_cast<int>(lowestRank) == HAND_SIZE-1) return true;
            return is_wheel_straight();

        }
        bool is_flush() const {
            if (cards.size() == 0) return true;
            for (Card card : cards) {
                if (card.suit != cards[0].suit) return false;
            }
            return true;
        }
        std::vector<size_t> getFreqPattern() const {
            std::vector<size_t> freqPattern;
            for (int i = 0; i<NUM_RANKS; ++i) {
                if (rankCounter[i] != 0) {
                    freqPattern.push_back(rankCounter[i]);
                }
            }
            std::sort(begin(freqPattern), end(freqPattern), std::greater<size_t>());
            return freqPattern; 
        }  
        std::vector<Rank> getUniqueRanks() const {
            std::vector<Rank> uniqueRanks;
            for (int i = 0; i<NUM_RANKS; ++i) {
                if (rankCounter[i] != 0) {
                    uniqueRanks.push_back(Rank(i+2));
                }
            }
            return uniqueRanks;
        }
        bool is_wheel_straight() const {
            if (cards.size() != HAND_SIZE) return false;
            bool has_ace = false;
            bool has_two = false;
            bool has_three = false;
            bool has_four = false;
            bool has_five = false;
            for (const Card& card : cards) {
                switch (card.rank) {
                    case Rank::ACE: has_ace=true; break;
                    case Rank::TWO: has_two=true; break;
                    case Rank::THREE: has_three=true; break;
                    case Rank::FOUR: has_four=true; break;
                    case Rank::FIVE: has_five = true; break;
                    default: continue;
                }
            }
            return has_ace&&has_two&&has_three&&has_four&&has_five;
        }

    public:
        Hand() : Hand(std::vector<Card>(0)) {}
        Hand(std::vector<Card> cards) : cards(cards), highestRank(Rank::TWO), rankCounter({}), lowestRank(Rank::ACE) {
            for (Card card : cards) {
                highestRank = std::max(card.rank, highestRank);
                lowestRank = std::min(card.rank, lowestRank);
                ++rankCounter[static_cast<int>(card.rank)-2];
            }
        }
        std::vector<Card> get_cards() const {return cards;}
        Rank get_highest_rank() const {
            return highestRank;
        }
        HandRank getHandRank() const {
            // step 1: are there cards
            if (cards.size() == 0) return HIGH_CARD;
            bool hand_is_flush = is_flush();
            std::vector<size_t> freq_pattern = getFreqPattern();
            bool hand_is_straight = is_straight();
            bool is_broadway = hand_is_straight && (lowestRank==Rank::TEN && highestRank==Rank::ACE);

            if (hand_is_straight && hand_is_flush && is_broadway) {
                return ROYAL_FLUSH;
            } else if (hand_is_flush && hand_is_straight) {
                return STRAIGHT_FLUSH;
            } else if (freq_pattern[0] == 4) {
                return FOUR_OF_A_KIND;
            } else if (freq_pattern.size()==2 && freq_pattern[0] == 3 && freq_pattern[1] == 2) {
                return FULL_HOUSE;
            } else if (hand_is_flush) {
                return FLUSH;
            } else if (hand_is_straight) {
                return STRAIGHT;
            } else if (freq_pattern[0]==3) {
                return THREE_OF_A_KIND;
            } else if (freq_pattern==TWO_PAIR_FREQ_PATTERN) {
                return TWO_PAIRS;
            } else if (freq_pattern[0]==2) {
                return ONE_PAIR;
            } else {
                return HIGH_CARD;
            }

        }
        double getValue() const {
            return getHandRank().value;
        }

        auto operator<=>(const Hand& other) const {
            return this->getValue() <=> other.getValue();
        }
    
    
};
#endif