#ifndef LOGIC_FORMULA_H
#define LOGIC_FORMULA_H

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <set>
#include <map>

class LogicFormula {
private:
    int n;
    std::vector<std::vector<bool>> table;
    std::vector<char> vars;

    std::vector<bool> toBinary(int num, int size);

    std::string getVar(int idx, bool neg);

    std::vector<std::string> simplifyMDNF(const std::vector<std::string>& minterms);

public:
    LogicFormula(int numVars);

    void setTableManually();

    void setTableRandom();

    void printTable();

    std::string buildSDNF();

    std::string buildSKNF();

    std::string buildMDNF();
};

#endif