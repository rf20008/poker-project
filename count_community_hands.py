import card
import deck
import get_best_hand
import hand

import tqdm

import collections
import itertools
import math
TEST_HAND = hand.Hand(cards=[
    card.Card(card.Suit.CLUB, card.Rank.ACE),
    card.Card(card.Suit.CLUB, card.Rank.TWO),
    card.Card(card.Suit.CLUB, card.Rank.THREE),
    card.Card(card.Suit.CLUB, card.Rank.FOUR),
    card.Card(card.Suit.CLUB, card.Rank.FIVE),
])

print(TEST_HAND.is_straight())
TEST_HAND = hand.Hand(cards=[
    card.Card(card.Suit.CLUB, card.Rank.ACE),
    card.Card(card.Suit.CLUB, card.Rank.KING),
    card.Card(card.Suit.CLUB, card.Rank.QUEEN),
    card.Card(card.Suit.CLUB, card.Rank.JACK),
    card.Card(card.Suit.DIAMOND, card.Rank.TEN),
])

print(TEST_HAND.is_straight())
def count_hands(cards: deck.Deck, card_functions: list[str], hand_size = 5, community_size=7) -> collections.Counter:
    """A Function that counts the number of hands of each type"""
    hand_counter: collections.Counter = collections.Counter()
    num_hands: int = math.comb(len(cards.cards), community_size)
    bar: tqdm.tqdm = tqdm.tqdm(total=num_hands)
    total = 0
    for possible_hand_cards in itertools.combinations(cards.cards, r=community_size):
        considered_hand: hand.Hand = hand.Hand(possible_hand_cards)
        best_hand: hand.Hand = get_best_hand.get_best_value_hand(community_hands=list(possible_hand_cards), player_hand = hand.Hand(), total_hand_size=5)
        hand_type: str = best_hand.get_hand_type()
        hand_counter[hand_type] += 1
        bar.update(1)
        total += 1
        if total % 10000 == 0:
            print(hand_counter)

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