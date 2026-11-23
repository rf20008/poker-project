import card
import deck
import get_best_hand
import hand

import collections
import itertools

def count_hands(cards: deck.Deck, card_functions: list[str], hand_size = 5) -> collections.Counter:
    """A Function that counts the number of hands of each type"""
    hand_counter = collections.Counter()
    for possible_hand_cards in itertools.combinations(cards.cards, r=hand_size):
        considered_hand = hand.Hand(possible_hand_cards)
        for funcname in card_functions:
            hand_allowed_func = getattr(considered_hand, funcname)
            hand_allowed = hand_allowed_func()
            if hand_allowed:
                hand_counter[funcname] += 1
    return hand_counter

HAND_FUNCS = [
    "is_royal_flush",
    "is_straight_flush",
    "is_four_of_a_kind",
    "is_full_house",
    "is_flush",
    "is_straight",
    "is_three_of_a_kind",
    "is_two_pairs",
    "is_one_pair",
    "is_high_card"
]

de = deck.Deck()
hand_count_results = count_hands(de, card_functions=HAND_FUNCS)
print(hand_count_results)