#/bin/bash
git clone --depth 1 https://github.com/p-ranav/indicators.git third_party/indicators
g++ -std=c++20 -O2 -Ithird_party/indicators/include count_hands.cpp -o count_hands
echo "Compiled"
./count_hands