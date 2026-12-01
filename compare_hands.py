'''How to compare 2 hands
Select the hands we want to compare
Pick S, the number of samples we want to do. Let’s say S=20,000 for now
Make a deck. Remove the cards you have and the cards the opponent you have from the deck D
Repeat the following S times:
Reset D to what it was in step 3
Pick a random sample C of 5 cards from the community deck
Use get_best_hand(your cards, community_cards) to find the value of the best hand
Use get_best_hand(opponents cards, community cards) to find the value of the opponent’s best hand
Compare. If your value is bigger, you win. If the values ire the same, it’s a same. If your value is smaller, you lose.
Keep track of these statistics: num_wins, num_ties, num_losses
Once done, print num_wins, num_ties, num_losses, and S
Repeat for all hands you want to do
'''

import random
from Card import Card, Suit, Rank
from Deck import Deck
from Hand import Hand
from get_best_hand import get_best_value_hand
import tqdm

S = 20000
num_wins = 0
num_ties = 0
num_losses = 0
deck = Deck() # Create Deck

# Create player's cards. Handpicked by me
p1_cards = Hand([Card(Suit.SPADE, Rank.ACE), Card(Suit.CLUB, Rank.KING)])
p2_cards = Hand([Card(Suit.HEART, Rank.JACK), Card(Suit.DIAMOND, Rank.JACK)])

# Remove each player's cards
deck.remove_hand(p1_cards)
deck.remove_hand(p2_cards)

# Check which hand is best given 5 random cards from the deck.
# Repeated S times
for i in tqdm.tqdm(range(S)):
    community_cards = random.sample(deck.cards, 5)

    p1_best_hand = get_best_value_hand(community_cards, p1_cards)
    p2_best_hand = get_best_value_hand(community_cards, p2_cards)

    if p1_best_hand > p2_best_hand:
        num_wins += 1
    elif p2_best_hand > p1_best_hand:
        num_losses += 1
    else:
        num_ties += 1


print(f"Wins: {num_wins}")
print(f"Losses: {num_losses}")
print(f"Ties: {num_ties}")
print(f"Sample Size: {S}")
