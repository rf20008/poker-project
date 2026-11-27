#include "card.hpp"
#include "Deck.hpp"
#include "hand.hpp"
#include "make_bars.hpp"

#include <vector>
#include <map>
#include <string_view>

#include <cstddef>
#include <indicators/progress_bar.hpp>
#include <string>
#include <limits>

using namespace std;
using ll=long long;
const size_t batch_size = 1000;
constexpr double NEG_INF = -std::numeric_limits<double>::infinity();

std::map<std::string_view, ll> count_hands(Deck deck, int community_size=7, int hand_size=5) {
    std::map<std::string_view, ll> hand_counter;
    uint64_t num_hands = n_choose_k(static_cast<int>(deck.getNumCards()), community_size);
    indicators::ProgressBar handBar = make_hand_bar(num_hands);
    size_t i = 0;
    for (const Hand& communityHand : deck.iterateOverPossibleCards(community_size)) {
        Deck communityDeck = Deck(communityHand.get_cards());
        double bestValue = NEG_INF;
        HandRank bestRank {"nan", bestValue};
        for (const Hand& hand : communityDeck.iterateOverPossibleCards(hand_size)) {
            HandRank hr = hand.getHandRank();
            if (hr.value > bestValue) {
                bestValue = hr.value;
                bestRank = hr;
            }
        }

        
        ++hand_counter[bestRank.hand_name];
        // update progress bar
        ++i;
        std::size_t done = i;
        if (done % batch_size == 0 || done == num_hands) {
            double pct = (static_cast<double>(done) / static_cast<double>(num_hands)) * 100.0;
            //cout<<pct<<endl;
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(2) << pct;

            std::string pct_str = oss.str(); // "3.14"
            handBar.set_option(
                indicators::option::PostfixText{
                    pct_str + "% ("+std::to_string(done) + " / " + std::to_string(num_hands) + " hands)"
                }
            );
            handBar.set_progress(pct);
        }
       
    }
    handBar.mark_as_completed();
    return hand_counter;
}

int main() {
    std::map<std::string_view, ll> handCounts = count_hands(Deck());
    for (std::pair<const std::string_view&, const ll> handCount : handCounts) {
        cout<<handCount.first<<": "<<handCount.second<<"\n";
    }
    return 0;
}
