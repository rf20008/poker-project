"""Poker Deck
Written by @ay136416
On November 6, 2026"""


import Hand
from Card import Card, Suit, Rank


from typing import Iterable
import itertools
import random

class Deck:
    cards: list[Card]
    def __init__(self) -> None:
        self.cards = []
        for suit in Suit:
            for rank in Rank:
                self.cards.append(Card(suit=suit, rank=rank))
    def deal_cards(self)-> Card:
        return self.cards.pop()
    
    def remove_hand(self, hand: Hand):
        for card in hand.cards:
            try:
                self.cards.remove(card)
            except ValueError as err:
                raise ValueError(f"Card {card.__repr__()} not in deck {self.cards}") from err
    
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