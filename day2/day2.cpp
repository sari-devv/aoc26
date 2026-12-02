#include "../aoc_utils.hpp"
#include "../default.hpp"

class Robot {
    enum Color {
        Red = 0,
        Orange,
        Yellow,
        Green,
        Blue,
        Violet,
        Last
    };

    int distBetweenColors(Color c1, Color c2) {
        if (c1 < c2) {
            return c2 - c1;
        }

        return Last - (c1 - c2);
    }

    Color charToColor(char c) {
        switch (c) {
        case 'r':
            return Color::Red;
        case 'o':
            return Color::Orange;
        case 'y':
            return Color::Yellow;
        case 'g':
            return Color::Green;
        case 'b':
            return Color::Blue;
        case 'v':
            return Color::Violet;
        default:
            assert(0);
        }
    }

    Color m_position{Color::Red};

  public:
    Robot() = default;

    int maxDistance(const string &instructions) {
        int distTravelled = 0;
        for (char c : instructions) {
            Color dstColor = charToColor(c);
            distTravelled += distBetweenColors(m_position, dstColor);
            m_position = dstColor;
        }

        return distTravelled;
    }
};

int main() {
    InputReader inputReader;
    inputReader.readInput(2);

    Robot robot;

    cout << robot.maxDistance(inputReader.getLines()[0]) << endl;

    return 0;
}
