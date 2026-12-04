#include "default.hpp"

#pragma once

class InputReader {
public:
    void readFile(const string& fileName);

    void readInput(int day);

    vector<string>& getLines();

private:
    vector<string> m_lines;
};

class StringTokenizer {
public:
    StringTokenizer() = delete;

    static vector<string> sGetTokens(string str, string delimiter);
};

template <typename ValueType> class TreeNode {
public:
    bool isLeaf() {
        return m_children.empty();
    }

    vector<TreeNode*>& getChildren() {
        return m_children;
    }

    TreeNode() = default;

    TreeNode(ValueType val) : m_val(val) {};

    ValueType getVal() {
        return m_val;
    }

    void addChild(TreeNode* pChild) {
        m_children.push_back(pChild);
    }

private:
    ValueType m_val;
    vector<TreeNode*> m_children;
};

struct PairHash {
    template <class T1, class T2>
    std::size_t operator()(const std::pair<T1, T2>& p) const {
        auto h1 = std::hash<T1>{}(p.first);
        auto h2 = std::hash<T2>{}(p.second);

        return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
    }
};

struct Point {
    Point(int row, int col) : m_row(row), m_col(col) {
    }
    int m_row{-1};
    int m_col{-1};

    bool operator==(const Point& other) const {
        return m_row == other.m_row && m_col == other.m_col;
    }
};

struct PointHash {
    std::size_t operator()(const Point& p) const {
        return std::hash<int>{}(p.m_row) ^ (std::hash<int>{}(p.m_col) << 1);
    }
};
