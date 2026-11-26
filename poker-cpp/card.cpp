// We need to rewrite the counting logic in C++, because counting community cards is too hard
#include <string>

std::string SUIT_NAMES[4 ]= {
    "CLUB", "DIAMOND", "HEART", "SPADE"
};

std::string RANK_NAMES[15] = {
    "-", "-", "TWO", "THREE", "FOUR", "FIVE", "SIX", "SEVEN", "EIGHT", "NINE", "TEN", "JACK", "QUEEN", "KING", "ACE"
};
enum class Suit : int{
    CLUB = 0,
    DIAMOND = 1,
    HEART = 2,
    SPADE = 3
};

enum class Rank : int {
    TWO = 2,
    THREE = 3,
    FOUR = 4,
    FIVE = 5,
    SIX = 6,
    SEVEN = 7,
    EIGHT = 8,
    NINE = 9,
    TEN = 10,
    JACK = 11,
    QUEEN = 12,
    KING = 13,
    ACE = 14
};

struct Card {
    Suit suit;
    Rank rank;
    Card(Suit suit, Rank rank) : suit(suit), rank(rank) {}
    std::string to_string() const {
        return std::string("This is a ") + RANK_NAMES[static_cast<int>(rank)] + " of " + SUIT_NAMES[static_cast<int>(suit)]+" .";
    }
};WHy i