#include "../aoc_utils.hpp"
#include "../default.hpp"
#include "microwave.hpp"

int main() {
    InputReader inputReader;
    inputReader.readInput(5);

    Microwave microwave(inputReader.getLines()[0]);

    cout << microwave.permutations() << endl;

    return 0;
}
