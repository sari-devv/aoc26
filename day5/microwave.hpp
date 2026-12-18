#pragma once

#include "../default.hpp"

class Microwave {
    string m_curr{"0"};

    enum class OpType {
        Replace,
        Oct,
        Mult,
        Add,
        Bksp,
        Div,
        Last
    };

    class Operation {
        vector<char> m_args;
        OpType m_type{OpType::Last};
        string m_opString;

    public:
        Operation(OpType type, vector<char> args, string opString);

        string operator()(string display);

        string& getStr();
    };

    vector<Operation> m_operations;

    static string replace(string curr, char A, char B);
    static string oct(string curr);
    static string mult(string curr, char A);
    static string add(string curr, char A);
    static string bksp(string curr);
    static string div(string curr, char A);

    void permutationsAux(int size, int idx, long currSum, long& res,
                         unordered_set<long>& resultSet);

public:
    Microwave(string instructions);

    long permutations();
};
