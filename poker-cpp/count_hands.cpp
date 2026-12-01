#include "card.hpp"
#include "Deck.hpp"
#include "hand.hpp"

#include <vector>
#include <map>
#include <string_view>

#include <cstddef>
#include <indicators/progress_bar.hpp>
#include <string>

using namespace std;
using ll=long long;
const size_t batch_size = 1000;
constexpr std::uint64_t n_choose_k(int n, int k) {
    if (n < 0 || k < 0 || k > n) {
        throw std::invalid_argument("n_choose_k requires 0 <= k <= n");
    }

    int r = std::min(k, n - k);
    std::uint64_t result = 1;

    for (int i = 1; i <= r; ++i) {
        // Divide cleanly because the product of any i consecutive integers is divisible by i!
        result = (result * static_cast<std::uint64_t>(n - r + i)) / static_cast<std::uint64_t>(i);
    }

    return result;
}
indicators::ProgressBar make_hand_bar(std::size_t num_hands) {
    return indicators::ProgressBar{
        indicators::option::BarWidth{40},
        indicators::option::Start{"["},
        indicators::option::Fill{"="},
        indicators::option::Lead{">"},
        indicators::option::Remainder{" "},
        indicators::option::End{"]"},
        indicators::option::ShowElapsedTime{true},
        indicators::option::ShowRemainingTime{true},
        indicators::option::PostfixText{"0 / " + std::to_string(num_hands) + " hands"},
        indicators::option::MaxProgress{num_hands}
    };
}

std::map<std::string_view, ll> count_hands(Deck deck, int hand_size = 5) {
    std::map<std::string_view, ll> hand_counter;
    uint64_t num_hands = n_choose_k(static_cast<int>(deck.getNumCards()), hand_size);
    indicators::ProgressBar handBar = make_hand_bar(num_hands);
    size_t i = 0;
    for (Hand hand : deck.iterateOverPossibleCards()) {
        ++i;
        HandRank hr = hand.getHandRank();
        ++hand_counter[hr.hand_name];
        // update progress bar
        std::size_t done = i + 1;
        if (done % batch_size == 0 || done == num_hands) {
            //double pct = (static_cast<double>(done) / static_cast<double>(num_hands)) * 100.0;
            //cout<<pct<<endl;
            handBar.set_option(
                indicators::option::PostfixText{
                    std::to_string(done) + " / " + std::to_string(num_hands) + " hands"
                }
            );
            handBar.set_progress(done);
            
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
