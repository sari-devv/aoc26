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

    int maxDistance2(const string &instructions) {
        int maxDist = 0;
        vi colorFreq(Color::Last, 0);

        for (char c : instructions) {
            colorFreq[charToColor(c)]++;
        }

        maxDist += 6 * colorFreq[0];

        Color lastColor = Color::Red;

        for (int i = colorFreq.size() - 1; i >= 1; i--) {
            if (colorFreq[i] < 1) {
                continue;
            }

            int distFromLastColor = distBetweenColors(lastColor, Color(i));
            if (colorFreq[i] >= 2) {
                maxDist += distFromLastColor + 6 * (colorFreq[i] - 1);
            }

            else {
                maxDist += distFromLastColor * colorFreq[i];
            }

            lastColor = Color(i);
        }

        return maxDist;
    }
};

int main() {
    InputReader inputReader;
    inputReader.readInput(2);

    Robot robot;

    // cout << robot.maxDistance(inputReader.getLines()[0]) << endl;
    cout << robot.maxDistance2(inputReader.getLines()[0]) << endl;

    return 0;
}
