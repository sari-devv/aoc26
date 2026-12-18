#include "microwave.hpp"
#include "../aoc_utils.hpp"
#include <ios>
#include <sstream>
#include <string>

Microwave::Microwave(string instructions) {
    /* Tokenize the instructions with spaces. */
    vector<string> tokens = StringTokenizer::sGetTokens(instructions, " ");

    for (string& instr : tokens) {
        if (instr[1] == 'o') {
            m_operations.push_back(Operation(OpType::Oct, {}, instr));
        } else if (instr[1] == 'b') {
            m_operations.push_back(Operation(OpType::Bksp, {}, instr));
        } else if (instr[1] == '/') {
            m_operations.push_back(Operation(OpType::Div, {instr[2]}, instr));
        } else if (instr[1] == '*') {
            m_operations.push_back(Operation(OpType::Mult, {instr[2]}, instr));
        } else if (instr.size() == 3) {
            m_operations.push_back(Operation(OpType::Add, {instr[1]}, instr));
        } else {
            m_operations.push_back(
                Operation(OpType::Replace, {instr[1], instr[4]}, instr));
        }
    }
}

Microwave::Operation::Operation(OpType type, vector<char> args, string opString)
    : m_args(std::move(args)), m_type(type), m_opString(opString) {
}

string& Microwave::Operation::getStr() {
    return m_opString;
}

string Microwave::Operation::operator()(string display) {
    switch (m_type) {
    case OpType::Add: {
        return Microwave::add(display, m_args[0]);
    }
    case OpType::Oct: {
        return Microwave::oct(display);
    }
    case OpType::Bksp: {
        return Microwave::bksp(display);
    }
    case OpType::Div: {
        return Microwave::div(display, m_args[0]);
    }
    case OpType::Replace: {
        return Microwave::replace(display, m_args[0], m_args[1]);
    }
    case OpType::Mult: {
        return Microwave::mult(display, m_args[0]);
    }
    default:
        assert(0);
    }
}

string Microwave::replace(string curr, char A, char B) {
    for (int i = 0; i < curr.size(); i++) {
        if (curr[i] != A) {
            continue;
        }

        curr[i] = B;
    }

    return curr;
}

string Microwave::oct(string curr) {
    std::stringstream ss;
    ss << std::oct << std::stol(curr);
    curr = ss.str();

    return curr;
}

string Microwave::mult(string curr, char A) {
    int num = std::stoi(curr);
    int x = A - '0';

    curr = std::to_string(num * x);

    return curr;
}

string Microwave::add(string curr, char A) {
    if (curr == "0") {
        curr = A;
        return curr;
    }

    curr += A;

    return curr;
}

string Microwave::bksp(string curr) {
    if (curr.size() <= 1) {
        return "0";
    }

    curr.pop_back();

    return curr;
}

string Microwave::div(string curr, char A) {
    int num = std::stoi(curr);
    int x = A - '0';

    curr = std::to_string(num / x);

    return curr;
}

long Microwave::permutations() {
    long res = 0;
    unordered_set<long> resultSet = {0};

    permutationsAux(1, 0, 0, res, resultSet);
    permutationsAux(2, 0, 0, res, resultSet);
    permutationsAux(3, 0, 0, res, resultSet);

    return res;
}

void Microwave::permutationsAux(int size, int idx, long currSum, long& res,
                                unordered_set<long>& resultSet) {
    static vector<string> currPermStrings;

    if (idx == size) {
        long currRes = std::stol(m_curr);
        if (resultSet.find(currRes) == resultSet.end()) {
            res += currRes;
            resultSet.insert(currRes);
        }
        cout << "DEBUG: Perm: ";
        for (auto& s : currPermStrings) {
            cout << s << " ";
        }
        cout << ", Sum: " << currRes << endl;

        return;
    }

    for (auto op : m_operations) {
        string prev = m_curr;
        m_curr = op(m_curr);
        currPermStrings.push_back(op.getStr());

        permutationsAux(size, idx + 1, currSum + std::stol(m_curr), res,
                        resultSet);

        currPermStrings.pop_back();
        m_curr = prev;
    }
}
