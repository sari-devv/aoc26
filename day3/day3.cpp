#include "../aoc_utils.hpp"
#include "../default.hpp"
#include <utility>

class Grid {
    vector<string> m_grid;

    /* A struct that defines a side:
     * Each side is defined by the point on which it starts and its length.
     */
    struct Side {
        Side(Point point, int length) : m_point(point), m_length(length) {};
        Point m_point;
        int m_length{-1};

        bool operator==(const Side& other) const = default;

        struct SideHash {
            std::size_t operator()(const Side& p) const {
                auto hash1 = PairHash{}(
                    std::make_pair(p.m_point.m_row, p.m_point.m_col));
                auto hash2 = std::hash<int>{}(p.m_length);

                return PairHash{}(std::make_pair(hash1, hash2));
            }
        };
    };

    unordered_set<Side, Side::SideHash> m_sideFreq;

    size_t N{0};

public:
    Grid(const vector<string>& lines) : m_grid(lines), N{lines.size()} {
    }

    int countSquares() {
        /* We count the squares by going through each row and checking all the
         * tree pairs in that row. Each tree pair is a unique side that starts
         * on that row and column, and with that length. Every square in the
         * grid is a pair of such sides with the same starting column and the
         * same length.
         *
         * So, we create a frequency map of all the unique squares, with the key
         * being a struct that contains the column number and length. Given this
         * frequency map, we could have created it at the beginning, then
         * counted how many pairs there are by taking each frequency and
         * calculating freq choose 2, since each 2 pairs form a square. But
         * since we're gonna go over each line, we can add up the amount
         * iteratively. We do that by adding the current frequency of the side
         * for every new side.
         */

        int squares = 0;

        for (int row = 0; row < N; row++) {
            for (int i = 0; i < N; i++) {
                if (m_grid[row][i] == '.') {
                    continue;
                }

                for (int j = i + 1; j < N; j++) {
                    if (m_grid[row][j] == '.') {
                        continue;
                    }
                    /* Insert the current side. */
                    int sideLength = j - i;
                    Side side(Point(row, i), sideLength);
                    m_sideFreq.insert(side);

                    /* Look for a side above us that forms a square. */
                    Side potentialPartner(Point(row - sideLength, i),
                                          sideLength);

                    if (m_sideFreq.find(potentialPartner) != m_sideFreq.end()) {
                        squares++;
                    }
                }
            }
        }

        return squares;
    }
};

int main() {
    InputReader inputReader;
    inputReader.readInput(3);

    Grid grid(inputReader.getLines());

    cout << grid.countSquares() << endl;

    return 0;
}
