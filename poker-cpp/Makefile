CXX := g++
CXXFLAGS := -std=c++20 -O2 -Ithird_party/indicators/include
INDICATORS_DIR := third_party/indicators
INDICATORS_HEADER := $(INDICATORS_DIR)/include/indicators/progress_bar.hpp

.PHONY: all clean deps

all: count_hands

deps: $(INDICATORS_HEADER)

$(INDICATORS_HEADER):
	mkdir -p third_party
	git clone --depth 1 https://github.com/p-ranav/indicators.git $(INDICATORS_DIR)

count_hands: count_hands.cpp | $(INDICATORS_HEADER)
	$(CXX) $(CXXFLAGS) count_hands.cpp -o count_hands

count_community_hands: count_community_hands.cpp | $(INDICATORS_HEADER)
	$(CXX) $(CXXFLAGS) count_community_hands.cpp -o count_community_hands
run: run-hands
run-hands: count_hands
	./count_hands

run-community: count_community_hands
	./count_community_hands


clean:
	rm -f poker_sim
	rm -f count_hands
	rm -f count_community_hands