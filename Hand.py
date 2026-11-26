""" 
Poker Hand
By @ay136416
Written on November 6, 2026
"""

from card import Card, Rank
import collections

HAND_SIZE = 5
FLUSH_SIZE = HAND_SIZE

FIVE_STRAIGHT = sorted([
    Rank.ACE,
    Rank.TWO,
    Rank.THREE,
    Rank.FOUR,
    Rank.FIVE
])
class Hand:
    cards: list[Card]
    def __init__(self, cards: list[Card] | None = None):
        """Create a Hand Object"""
        if cards is None: # we want to avoid mutating default arguments
            cards = list() # create an empty hand
        self.cards = cards
    
    def is_royal_flush(self) -> bool:
        """Return whether this hand is a royal flush"""
        return self.is_straight_flush() and self._get_highest_rank() == Rank.ACE and self._get_lowest_rank() == Rank.TEN
    
    def _get_rank_ctr(self) -> bool:
        rank_ctr = collections.Counter()
        for card in self.cards:
            rank_ctr[card.rank] += 1
        return rank_ctr

    def _is_all_of_same_suit(self) -> bool:
        """Return whether all cards in this hand are of the same suit"""
        if len(self.cards) == 0:
            return True # vacuously true, there are no cards in this hand
        
        return all(card.suit == self.cards[0].suit for card in self.cards)
    
    def _get_highest_rank(self) -> Rank:
        """Get the rank of the card with the highest rank (assuming ace-high)"""
        return max(card.rank for card in self.cards)
        
    def _get_lowest_rank(self) -> Rank:
        """Get the rank of the card with the lowest rank (assuming ace-high)"""
        return min(card.rank for card in self.cards)

    def _count_cards_of_rank(self, rank: Rank) -> int:
        """Get the number of cards with rank `rank` in the hand"""
        return sum(1 for c in self.cards if c.rank == rank )
        
    def is_straight_flush(self) -> bool:
        """Return whether the hand is a straight flush"""
        return self.is_straight() and self.is_flush()


        #raise NotImplementedError("This method is not implemented yet")
    
    def is_four_of_a_kind(self) -> bool:
        """Return whether the hand is a four of a kind"""

        # does any rank appear at least 4 times?
        for rank in Rank:
            if self._count_cards_of_rank(rank) >= 4:
                return True
        return False

    def is_full_house(self) -> bool:
        """Return whether the hand is a ful house"""
        # determine whether 3 of one hand + 2 of another
        has_three_of_one_kind: bool = False
        has_two_of_another_kind: bool = False

        for rank in Rank:
            if self._count_cards_of_rank(rank)==3:
                has_three_of_one_kind = True
            if self._count_cards_of_rank(rank)==2:
                has_two_of_another_kind = True
        return has_three_of_one_kind and has_two_of_another_kind
    
    def is_flush(self) -> bool:
        """Return whether the hand is a flush"""
        return self._is_all_of_same_suit()
    
    def is_straight(self) -> bool:
        """Return whether the hand is a straight"""
        # get the highest rank
        if sorted(set(card.rank for card in self.cards)) == FIVE_STRAIGHT:
            return True
        highest_rank: Rank = self._get_highest_rank()

        if highest_rank <= Rank.FOUR: # no straight can have highest <=4
            return False
        highest_rank_val: int = highest_rank.value
    
        # determine which ranks are needed
        ranks_values_needed = [highest_rank_val, highest_rank_val-1, highest_rank_val-2, highest_rank_val-3, highest_rank_val-4]
        # if lowest is a 1, we make oit an ace
        if ranks_values_needed[4] == 1:
            ranks_values_needed[4] = Rank.ACE.value # make it an ace
        ranks_needed = [Rank(value) for value in ranks_values_needed]

        # determine whether all ranks are present
        return sorted(card.rank for card in self.cards) == sorted(ranks_needed)
        

    def is_three_of_a_kind(self) -> bool:
        """Return whether this hand is a three of kind"""
        has_three_of_one_kind: bool = False
        for rank in Rank:
            if self._count_cards_of_rank(rank)==3:
                return True
        return False
    
    def is_two_pairs(self)->bool:
        """Returns whether this card is two pairs"""
        return sorted(self._get_rank_ctr().values()) == [1,2,2]
            
    def is_one_pair(self) -> bool:
        """Returns whether this is one hand"""
        return sorted(self._get_rank_ctr().values()) == [1,1,1,2]
        raise NotImplementedError("This method is not implemented yet")
    
    def is_high_card(self) -> bool:
        """Return whether this is a high card"""
        return sorted(self._get_rank_ctr()) == [1,1,1,1,1]
    def get_hand_type(self) -> str:
        if self.is_royal_flush():
            return "royal flush"
        elif self.is_straight_flush():
            return "straight flush"
        elif self.is_four_of_a_kind():
            return "four of a kind"
        elif self.is_full_house():
            return "Full House"
        elif self.is_flush():
            return "Flush"
        elif self.is_straight():
            return "Straight"
        elif self.is_three_of_a_kind():
            return "Three of a kind"
        elif self.is_two_pairs():
            return "Two pairs"
        elif self.is_one_pair():
            return "One pair"
        else:
            return "High card"
    def value(self) -> float:
        """Return the value of this hand. 
        This should return a number R, such that 
        for all hands H that are beaten by R, H.value()>R, 
        and for all hands H that tie with R, H.value() == R,
        and for all hands H that lose to R, H.value()<R"""

        if self.is_royal_flush():
            return 9
        elif self.is_straight_flush():
            return 8
        elif self.is_four_of_a_kind():
            return 7
        elif self.is_full_house():
            return 6
        elif self.is_flush():
            return 5
        elif self.is_straight():
            return 4
        elif self.is_three_of_a_kind():
            return 3
        elif self.is_two_pairs():
            return 2
        elif self.is_one_pair():
            return 1
        else:
            return 0
    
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
            

            

    