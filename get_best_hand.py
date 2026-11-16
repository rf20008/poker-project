
import itertools


import card
import deck
import hand

def get_best_value_hand(
    community_hands: list[card.Card], 
    player_hand: hand.Hand, 
    total_hand_size = hand.HAND_SIZE
) -> hand.Hand:
    best_hand: hand.Hand = hand.Hand(cards=player_hand.cards)
    best_hand_value: float = best_hand.value()
    for remaining_cards in itertools.combinations(community_hands, r=total_hand_size - len(player_hand)):
        test_hand: hand.Hand = Hand(cards=player_hand.cards + remaining_cards)
        hand_val: float = test_hand.value()
        if hand_val > best_hand_value:
            best_hand = test_hand
            best_hand_value = best_hand.value()
    return best_hand



