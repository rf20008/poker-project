""" 
Poker Card
By @ay136416
Written on November 6, 2026
"""

import enum
class Suit(enum.IntEnum):
    CLUB = 0
    DIAMOND = 1
    HEART = 2
    SPADE = 3

class Rank(enum.IntEnum):
    TWO = 2
    THREE = 3
    FOUR = 4
    FIVE = 5
    SIX = 6
    SEVEN = 7
    EIGHT = 8
    NINE = 9
    TEN = 10
    JACK = 11
    QUEEN = 12
    KING = 13
    ACE = 14

class Card:
    suit: Suit
    rank: Rank
    def __init__(self, suit: Suit, rank: Rank):
        self.suit = suit
        self.rank = rank
    def __eq__(self, other: "Card"):
        if not isinstance(other, type(self)):
            return False
        return self.suit ==other.suit and self.rank==other.rank
    # You can add methods here as needed
    def __str__(self) -> str:
        '''outputs the Card'''
        return f'This is a {self.rank.name} of {self.suit.name}'
    def __repr__(self) -> str:
        return f"Card(suit=Suit.{self.suit.name}, rank=Rank.{self.rank.name})"
if __name__ == "__main__":
    four_c = Card(Suit.CLUB, Rank.FOUR)
    print(four_c)