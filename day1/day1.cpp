#include "../aoc_utils.hpp"
#include "../default.hpp"
#include <functional>

int main() {
    InputReader reader;
    reader.readInput(1);

    auto &rLines = reader.getLines();

    /* Frequency map. */
    unordered_map<int, int> freqMap;

    for (string &line : rLines) {
        freqMap[stoi(line)] += 1;
    }

    /* Part 1 */
    // set<ii, std::greater<ii>> values;

    /* Part 2 */
    set<ii> values;

    for (auto it : freqMap) {
        values.insert(ii(it.second, it.first));
    }

    int res = 1;
    auto valuesIt = values.begin();
    for (int i = 0; i < 3; i++) {
        if (valuesIt == values.end()) {
            break;
        }
        res *= valuesIt->second;
        valuesIt++;
    }

    cout << res << endl;

    return 0;
}
