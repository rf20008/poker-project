#pragma once
#ifndef POKER_HAND_CPP
#define POKER_HAND_CPP
#include "card.hpp"
#include <string_view>
#include <vector>
#include <algorithm>
#include <array>
inline constexpr int HAND_SIZE = 5;
inline constexpr int FLUSH_SIZE = 5;
struct HandRank {
    std::string_view hand_name;
    double value;
    constexpr HandRank(std::string_view hand_name, double value) : hand_name(hand_name), value(value) {}
};
inline constexpr HandRank HIGH_CARD("high card", 0);
inline constexpr HandRank ONE_PAIR("one pair", 1);
inline constexpr HandRank TWO_PAIRS("two pairs", 2);
inline constexpr HandRank THREE_OF_A_KIND("three of a kind", 3);
inline constexpr HandRank STRAIGHT("straight", 4);
inline constexpr HandRank FLUSH("flush", 5);
inline constexpr HandRank FULL_HOUSE("Full House", 6);
inline constexpr HandRank FOUR_OF_A_KIND("Four of a Kind", 7);
inline constexpr HandRank STRAIGHT_FLUSH("Straight Flush", 8);
inline constexpr HandRank ROYAL_FLUSH("Royal Flush", 9);

inline constexpr std::vector<Rank> FIVE_STRAIGHT = {
    Rank::ACE,
    Rank::TWO,
    Rank::THREE,
    Rank::FOUR,
    Rank::FIVE
};
struct Hand {
    private:
        std::vector<Card> cards;
        Rank highestRank;
        std::array<size_t, NUM_RANKS> rankCounter;

        Rank lowestRank;
        bool is_flush() const {
            if (cards.length() == 0) return true;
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
        Hand() : cards(std::vector<Card>(0));
        Hand(std::vector<Card> cards) : cards(cards), highestRank(Rank::TWO), lowestRank(Rank::ACE) {
            for (Card card : cards) {
                highestRank = std::max(card.rank, highestRank);
                lowestRank = std::min(card.rank, lowestRank);
                ++rankCounter[static_cast<int>(card.rank)-2];
            }
        }
        std::vector<Card> get_cards() const {return cards;}
        Rank get_highest_rank() const {

        }
        HandRank getHandRank() const {
            // step 1: are there cards
            if (cards.size() == 0) return HIGH_CARD;
            bool hand_is_flush = is_flush();
            std::vector<size_t> freq_pattern = getFreqPattern();
            std::vector<Rank> unique_vals = getUniqueRanks();




        }
        double getValue() const {
            return getHandRank().value;
        }

        auto operator<=>(const Hand& other) const {
            return this.getValue() <=> other.getValue();
        }
    
    
};
#endif