// implementation of a deck
#pragma once
#ifndef POKER_CPP_DECK_IMPL_HPP
#define POKER_CPP_DECK_IMPL_HPP
#include "card.hpp"
#include "hand.hpp"
#include "combination_iterator.hpp"
#include <vector>
#include <random>
#include <cstddef>
#include <algorithm>
#include <stdexcept>

class Deck {
    private:
        std::vector<Card> cards;
    public:
        Deck() {
            for (int i = 0; i<52; ++i) {
                cards.push_back(Card(i));
            }
        }
        Deck(std::vector<Card> cards) : cards(cards) {}
        size_t getNumCards() {return cards.size();}
        std::vector<Card> getCards() {return cards;}
        Card top_card() {return cards.back();}
        Card deal_card() {
            Card top = cards.back(); 
            cards.pop_back(); 
            return top;
        }
        void remove_hand(const std::vector<Card>& cardsToRemove) {
            for (const Card& cardToRemove : cardsToRemove) {
                std::vector<Card>::iterator it = std::find(begin(cards), end(cards), cardToRemove);
                if (it == cards.end()) {
                    throw std::runtime_error("card not in hand to remove");
                } else {
                    cards.erase(it);
                }
            }
        }
        CombinationRange iterateOverPossibleCards(int hand_size=5) {
            return CombinationRange{cards, hand_size};
        }

        std::vector<Hand> sample_random_hands(
            int hand_size,
            std::size_t num_hands,
            std::mt19937_64& rng
        ) {
            int n = static_cast<int>(cards.size());
            if (hand_size < 0 || hand_size > n) {
                throw std::invalid_argument("hand_size must be between 0 and cards.size()");
            }

            std::vector<Hand> sampled;
            sampled.reserve(num_hands);

            std::vector<Card> chosen;
            chosen.reserve(static_cast<std::size_t>(hand_size));

            for (std::size_t i = 0; i < num_hands; ++i) {
                chosen.clear();
                std::sample(
                    cards.begin(),
                    cards.end(),
                    std::back_inserter(chosen),
                    hand_size,
                    rng
                );
                sampled.emplace_back(chosen);
            }

            return sampled;
        }
};

#endif