
import itertools


from Card import Card, Suit, Rank
from Deck import Deck
from Hand import Hand

def get_best_value_hand(
    community_hands: list[Card], 
    player_hand: Hand, 
    total_hand_size: int = 5 # Hand.HAND_SIZE
) -> Hand:
    '''Gets the best hand of a hand size of 5. '''
    best_hand: Hand = Hand(cards=player_hand.cards)

    best_hand_value: float = float('-inf')
    if len(best_hand) > 0:
        best_hand_value= best_hand.fast_value()
    for remaining_cards in itertools.combinations(community_hands+player_hand.cards, r=total_hand_size):
        test_hand: Hand = Hand(cards=remaining_cards)
        hand_val: float = test_hand.fast_value()
        if hand_val > best_hand_value:
            best_hand = test_hand
            best_hand_value = hand_val
    return best_hand
