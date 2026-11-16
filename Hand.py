""" 
Poker Hand
By @ay136416
Written on November 6, 2026
"""

from card import Card, Rank

HAND_SIZE = 5
class Hand:
    cards: list[Card]
    def __init__(self, cards: list[Card]):
        """Create a Hand Object"""
        self.cards = cards
    
    def is_royal_flush(self) -> bool:
        """Return whether this hand is a royal flush"""
        return self._is_all_of_same_suit() and self.is_straight_flush() and self._get_highest_value_rank == Rank.ACE
    
    def _is_all_of_same_suit(self) -> bool:
        """Return whether all cards in this hand are of the same suit"""
        if len(self.cards) == 0:
            return True # vacuously true, there are no cards in this hand
        
        return all(card.suit == self.cards[0].suit for card in self.cards)
    
    def _get_highest_value_rank(self) -> Rank:
        """Get the rank of the card with the highest rank (assuming ace-high)"""
        return max(card.rank for card in self.cards)

    def is_straight_flush(self) -> bool:
        """Return whether the hand is a straight flush"""

        # get highest value card

        raise NotImplementedError("This method is not implemented yet")
    
    def is_four_of_a_kind(self) -> bool:
        """Return whether the hand is a four of a kind"""
        raise NotImplementedError("This method is not implemented yet")

    def is_full_house(self) -> bool:
        """Return whether the hand is a ful house"""
        raise NotImplementedError("This method is not implemented yet")
    
    def is_flush(self) -> bool:
        """Return whether the hand is a flush"""
        raise NotImplementedError("This method is not implemented yet")
    
    def is_straight(self) -> bool:
        """Return whether the hand is a straight"""
        raise NotImplementedError("This method is not implemented yet")

    def is_three_of_a_kind(self) -> bool:
        """Return whether this hand is a three of kind"""
        raise NotImplementedError("This method is not implemented yet")
    
    def is_two_pairs(self)->bool:
        """Returns whether this card is two pairs"""
        raise NotImplementedError("This method is not implemented yet")
            
    def is_one_pair(self) -> bool:
        """Returns whether this is one hand"""
        raise NotImplementedError("This method is not implemented yet")
    
    def is_high_card(self) -> bool:
        """Return whether this is a high card"""
        raise NotImplementedError("This method is not implemented yet")

    def value(self) -> float:
        """Return the value of this hand. 
        This should return a number R, such that 
        for all hands H that are beaten by R, H.value()>R, 
        and for all hands H that tie with R, H.value() == R,
        and for all hands H that lose to R, H.value()<R"""
        raise NotImplementedError("This method is not implemented yet")
    
    def __gt__(self, other):
        """Return whether self>other, that is, whether self beats other"""
        return self.value() > other.value()
    
    def __lt__(self, other):
        """Return whether self<other, that is, whether self is beaten by other"""
        return self.value() < other.value()

    def __ge__(self, other):
        return self.value() >= other.value()
    
    def __le__(self, other):
        return self.equal() <= other.value()
    
    def __eq__(self, other):
        return self.cards == other.cards
    
    def __len__(self):
        """Return how many cards there are in this hand"""
        return len(self.cards)
            

            

    