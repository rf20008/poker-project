"""Poker Deck
Written by @ay136416
On November 6, 2026"""


import Hand
import Card

import itertools


class Deck:
    cards: list[Card]
    def __init__(self):
        self.cards = []
        for suit in card.Suit:
            for rank in card.Rank:
                self.cards.append(Card(suit=suit, rank=rank))
    def deal_cards(self)-> Card:
        return self.cards.pop()
    
    def set_cards(self, new_cards: list[Card]):
        self.cards = new_cards
    
    def iterate_over_hands(self, hand_size=5) -> Iterable[Hand]:
        """Return a generator that returns all hands in the deck"""
        for card_list in itertools.combinations(self.cards, hand_size):
            yield Hand(card_list)
