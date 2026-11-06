"""Poker Deck
Written by @ay136416
On November 6, 2026"""


import hand
import card
from card import Card, Suit, 

from typing import Iterable
import itertools
import random

class Deck:
    cards: list[Card]
    def __init__(self):
        self.cards = []
        for suit in card.Suit:
            for rank in card.Rank:
                self.cards.append(Card(suit=suit, rank=rank))
    def deal_cards(self)-> Card:
        return self.cards.pop()
    
    def remove_hand(self, hand: Hand):
        for card in hand.cards:
            self.cards.remove(card)
    
    def set_cards(self, new_cards: list[Card]):
        self.cards = new_cards
    
    def iterate_over_hands(self, hand_size=5) -> Iterable[Hand]:
        """Return a generator that returns all hands in the deck"""
        for card_list in itertools.combinations(self.cards, hand_size):
            yield Hand(card_list)

    def get_random_hands(self, hand_size=5, num_hands = 1000) -> list[Hand]:
        all_hands = list(itertools.combinations(self.cards, hand_size))
        random.shuffle(all_hands)
        return all_hands[:num_hands]