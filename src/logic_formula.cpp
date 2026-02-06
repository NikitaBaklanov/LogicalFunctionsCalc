#include "logic_formula.h"
#include <iostream>
#include <random>
#include <limits>

using namespace std;

vector<bool> LogicFormula::toBinary(int num, int size) {
    vector<bool> res(size);
    for (int i = 0; i < size; i++) {
        res[size - 1 - i] = num % 2;
        num /= 2;
    }
    return res;
}

string LogicFormula::getVar(int idx, bool neg) {
    return neg ? "!" + string(1, vars[idx]) : string(1, vars[idx]);
}

vector<string> LogicFormula::simplifyMDNF(const vector<string>& minterms) {
    cout << "\n=== УПРОЩЕНИЕ МДНФ МЕТОДОМ КВАЙНА ===\n";

    if (minterms.empty()) {
        cout << "Минтермы отсутствуют.\n";
        return {};
    }

    cout << "Исходные минтермы (" << minterms.size() << "):\n";
    for (int i = 0; i < minterms.size(); i++) {
        cout << "  M" << i << ": " << minterms[i] << endl;
    }

    vector<pair<int, int>> terms; 
    for (const string& term : minterms) {
        int mask = 0, neg_mask = 0;
        for (int i = 0; i < n; i++) {
            if (term.find(vars[i]) != string::npos) {
                mask = mask | (1 << (n - 1 - i));
                if (term.find("!" + string(1, vars[i])) != string::npos) {
                    neg_mask = neg_mask | (1 << (n - 1 - i));
                }
            }
        }
        terms.push_back({ mask, neg_mask });
    }

    cout << "\nПредставление в виде масок:\n";
    for (int i = 0; i < terms.size(); i++) {
        cout << "  M" << i << ": mask=";
        for (int j = 0; j < n; j++) {
            bool has_var = terms[i].first & (1 << (n - 1 - j));
            bool neg = terms[i].second & (1 << (n - 1 - j));
            if (has_var) {
                cout << (neg ? "0" : "1");
            }
            else {
                cout << "-";
            }
        }
        cout << " (терм: " << minterms[i] << ")" << endl;
    }

    vector<string> result;
    vector<bool> used(minterms.size(), false);
    bool found_simplification = false;

    for (int i = 0; i < n; i++) {
        cout << "\nПопытка исключить переменную " << vars[i] << ":\n";
        map<pair<int, int>, int> count_map;

        for (const auto& term : terms) {
            int new_mask = term.first & ~(1 << (n - 1 - i));
            int new_neg = term.second & ~(1 << (n - 1 - i));
            count_map[{new_mask, new_neg}]++;
        }

        for (const auto& count_entry : count_map) {
            auto key = count_entry.first;
            int cnt = count_entry.second;

            if (cnt >= 2) {
                found_simplification = true;
                cout << "  V Найдено " << cnt << " минтерма с одинаковой маской без " << vars[i] << ":\n";

                vector<int> matching_terms;
                for (int k = 0; k < terms.size(); k++) {
                    int check_mask = terms[k].first & ~(1 << (n - 1 - i));
                    int check_neg = terms[k].second & ~(1 << (n - 1 - i));
                    if (check_mask == key.first && check_neg == key.second) {
                        matching_terms.push_back(k);
                    }
                }

                cout << "    Минтермы: ";
                for (int k = 0; k < matching_terms.size(); k++) {
                    cout << "M" << matching_terms[k];
                    if (k < matching_terms.size() - 1) cout << ", ";
                }
                cout << endl;

                string simplified;
                for (int j = 0; j < n; j++) {
                    if (j == i) continue;
                    if (key.first & (1 << (n - 1 - j))) {
                        bool neg = key.second & (1 << (n - 1 - j));
                        if (!simplified.empty()) 
                            simplified += "&";
                        simplified += getVar(j, neg);
                    }
                }

                if (!simplified.empty()) {
                    cout << "    Получен импликант: " << simplified << endl;
                    result.push_back(simplified);

                    for (int k = 0; k < terms.size(); k++) {
                        int check_mask = terms[k].first & ~(1 << (n - 1 - i));
                        int check_neg = terms[k].second & ~(1 << (n - 1 - i));
                        if (check_mask == key.first && check_neg == key.second) {
                            used[k] = true;
                        }
                    }
                }
            }
        }

        if (!found_simplification) {
            cout << "  X Не удалось исключить переменную " << vars[i] << endl;
        }
    }

    cout << "\nНеиспользованные минтермы:\n";
    for (int i = 0; i < minterms.size(); i++) {
        if (!used[i]) {
            cout << "  M" << i << ": " << minterms[i] << endl;
            result.push_back(minterms[i]);
        }
    }

    set<string> unique_terms(result.begin(), result.end());
    vector<string> final_result(unique_terms.begin(), unique_terms.end());

    cout << "\nИтоговые импликанты (" << final_result.size() << "):\n";
    for (int i = 0; i < final_result.size(); i++) {
        cout << "  I" << i << ": " << final_result[i] << endl;
    }

    cout << "=== ЗАВЕРШЕНО УПРОЩЕНИЕ МДНФ ===\n";
    return final_result;
}

LogicFormula::LogicFormula(int numVars) : n(numVars) {
    vars = { 'x', 'y', 'z', 'u', 'v' };
}

void LogicFormula::setTableManually() {
    cout << "\n=== РУЧНОЙ ВВОД ТАБЛИЦЫ ИСТИННОСТИ ===\n";

    table.clear();
    table.resize(1 << n, vector<bool>(n + 1));

    // Автоматически заполняем все комбинации переменных
    for (int row = 0; row < (1 << n); row++) {
        vector<bool> binary = toBinary(row, n);
        for (int col = 0; col < n; col++) {
            table[row][col] = binary[col];
        }
    }

    vector<vector<int>> tempTable(1 << n, vector<int>(n + 1, -1));

    // Заполняем переменные в tempTable (автоматически)
    for (int row = 0; row < (1 << n); row++) {
        vector<bool> binary = toBinary(row, n);
        for (int col = 0; col < n; col++) {
            tempTable[row][col] = binary[col];
        }
    }

    auto clearConsole = []() { system("cls"); };

    auto printCurrentTable = [&](int currentRow = -1, int currentCol = -1) {
        clearConsole();
        cout << "=== ЗАПОЛНЕНИЕ ТАБЛИЦЫ ИСТИННОСТИ ===\n\n";
        for (int i = 0; i < n; i++) {
            cout << vars[i] << "\t";
        }
        cout << "f\n";

        for (int i = 0; i <= n; i++) {
            cout << "---\t";
        }
        cout << "\n";

        for (int row = 0; row < (1 << n); row++) {
            if (currentRow == row) {
                cout << "> ";
            }
            else {
                cout << "  ";
            }

            for (int col = 0; col <= n; col++) {
                if (col < n) {
                    cout << " " << tempTable[row][col] << "\t";
                }
                else {
                    if (row == currentRow && currentCol == n) {
                        cout << "[?]\t";
                    }
                    else if (tempTable[row][col] == -1) {
                        cout << " _\t";
                    }
                    else {
                        cout << " " << tempTable[row][col] << "\t";
                    }
                }
            }
            cout << "\n";
        }

        cout << "\n";
        };


    for (int row = 0; row < (1 << n); row++) {
        printCurrentTable(row, n);

        cout << "\nВведите значение функции f (0 или 1): ";

        int value;
        while (true) {
            if (!(cin >> value)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                printCurrentTable(row, n);
                cout << "\nОшибка! Введите 0 или 1: ";
            }
            else if (value != 0 && value != 1) {
                printCurrentTable(row, n);
                cout << "\nОшибка! Введите 0 или 1: ";
            }
            else {
                tempTable[row][n] = value;
                break;
            }
        }
    }

    for (int row = 0; row < (1 << n); row++) {
        for (int col = 0; col <= n; col++) {
            table[row][col] = tempTable[row][col];
        }
    }

    clearConsole();
    cout << "\n=== ТАБЛИЦА УСПЕШНО ВВЕДЕНА ===\n";
    printTable();

    cout << "\nДля продолжения нажмите Enter...";
    cin.ignore();
    cin.get();
}

void LogicFormula::setTableRandom() {
    cout << "\n=== ГЕНЕРАЦИЯ СЛУЧАЙНОЙ ТАБЛИЦЫ ===\n";
    random_device rd;
    mt19937 gen(rd());
    bernoulli_distribution dist(0.5);

    table.clear();
    cout << "Сгенерированная таблица истинности:\n";
    for (int i = 0; i < n; i++) {
        cout << vars[i] << " ";
    }
    cout << "f\n";

    for (int i = 0; i < (1 << n); i++) {
        vector<bool> row = toBinary(i, n);
        row.push_back(dist(gen));
        table.push_back(row);

        cout << "  ";
        for (int j = 0; j <= n; j++) {
            cout << row[j] << " ";
        }
        cout << "  (десятичное: " << i << ")\n";
    }
    cout << "=== ТАБЛИЦА СГЕНЕРИРОВАНА ===\n";
}

void LogicFormula::printTable() {
    cout << "\n=== ТАБЛИЦА ИСТИННОСТИ ===\n";
    for (int i = 0; i < n; i++) {
        cout << vars[i] << " ";
    }
    cout << "f   Десятичное\n";

    for (int i = 0; i < table.size(); i++) {
        int decimal = 0;
        for (int j = 0; j < n; j++) {
            cout << table[i][j] << " ";
            decimal = decimal * 2 + table[i][j];
        }
        cout << "| " << table[i][n];
        cout << "   " << decimal << endl;
    }
}

string LogicFormula::buildSDNF() {
    cout << "\n=== ПОСТРОЕНИЕ СДНФ ===\n";
    vector<string> minterms;
    int true_rows = 0;

    cout << "Поиск строк, где f = 1:\n";
    for (int row_num = 0; row_num < table.size(); row_num++) {
        const auto& row = table[row_num];
        if (row[n]) {
            true_rows++;
            cout << "  Строка " << row_num << " (";
            for (int j = 0; j < n; j++) cout << row[j];
            cout << "): f = 1 -> строим конъюнкцию:\n    ";

            string term;
            for (int i = 0; i < n; i++) {
                if (!term.empty()) term += "&";
                string var_part = getVar(i, !row[i]);
                term += var_part;
                cout << var_part;
                if (i < n - 1) cout << " & ";
            }
            minterms.push_back(term);
            cout << endl;
        }
    }

    if (minterms.empty()) {
        cout << "Нет строк, где f = 1. СДНФ = 0\n";
        return "0";
    }

    cout << "\nНайдено " << true_rows << " строк с f = 1\n";
    cout << "Собранные минтермы:\n";
    for (int i = 0; i < minterms.size(); i++) {
        cout << "  M" << i << ": " << minterms[i] << endl;
    }

    string result;
    cout << "\nОбъединяем минтермы дизъюнкцией:\n";
    for (size_t i = 0; i < minterms.size(); i++) {
        if (i > 0) {
            result += " v ";
            cout << " v ";
        }
        result += minterms[i];
        cout << minterms[i];
    }

    cout << "\n\nИтоговая СДНФ: " << result << endl;
    cout << "=== ПОСТРОЕНИЕ СДНФ ЗАВЕРШЕНО ===\n";
    return result;
}

string LogicFormula::buildSKNF() {
    cout << "\n=== ПОСТРОЕНИЕ СКНФ ===\n";
    vector<string> maxterms;
    int false_rows = 0;

    cout << "Поиск строк, где f = 0:\n";
    for (int row_num = 0; row_num < table.size(); row_num++) {
        const auto& row = table[row_num];
        if (!row[n]) {
            false_rows++;
            cout << "  Строка " << row_num << " (";
            for (int j = 0; j < n; j++) cout << row[j];
            cout << "): f = 0 -> строим дизъюнкцию:\n    (";

            string term;
            for (int i = 0; i < n; i++) {
                if (i > 0) term += " v ";
                string var_part = getVar(i, row[i]);
                term += var_part;
                cout << var_part;
                if (i < n - 1) cout << " v ";
            }
            string maxterm = "(" + term + ")";
            maxterms.push_back(maxterm);
            cout << ")\n";
        }
    }

    if (maxterms.empty()) {
        cout << "Нет строк, где f = 0. СКНФ = 1\n";
        return "1";
    }

    cout << "\nНайдено " << false_rows << " строк с f = 0\n";
    cout << "Собранные макстермы:\n";
    for (int i = 0; i < maxterms.size(); i++) {
        cout << "  M" << i << ": " << maxterms[i] << endl;
    }

    string result;
    cout << "\nОбъединяем макстермы конъюнкцией:\n";
    for (size_t i = 0; i < maxterms.size(); i++) {
        if (i > 0) {
            result += " ";
            cout << " ";
        }
        result += maxterms[i];
        cout << maxterms[i];
    }

    cout << "\n\nИтоговая СКНФ: " << result << endl;
    cout << "=== ПОСТРОЕНИЕ СКНФ ЗАВЕРШЕНО ===\n";
    return result;
}

string LogicFormula::buildMDNF() {
    cout << "\n=== ПОСТРОЕНИЕ МДНФ ===\n";
    vector<string> minterms;

    cout << "Сбор минтермов из СДНФ:\n";
    for (int row_num = 0; row_num < table.size(); row_num++) {
        const auto& row = table[row_num];
        if (row[n]) {
            string term;
            for (int i = 0; i < n; i++) {
                if (!term.empty()) term += "&";
                term += getVar(i, !row[i]);
            }
            minterms.push_back(term);
            cout << "  Строка " << row_num << ": " << term << endl;
        }
    }

    if (minterms.empty()) {
        cout << "Нет истинных строк. МДНФ = 0\n";
        return "0";
    }

    if (minterms.size() == (1 << n)) {
        cout << "Все строки истинны. МДНФ = 1\n";
        return "1";
    }

    cout << "\nВсего минтермов: " << minterms.size() << endl;

    vector<string> simplified = simplifyMDNF(minterms);

    if (simplified.empty()) {
        cout << "После упрощения не осталось импликант. МДНФ = 0\n";
        return "0";
    }

    string result;
    cout << "\nОбъединяем импликанты дизъюнкцией:\n";
    for (size_t i = 0; i < simplified.size(); i++) {
        if (i > 0) {
            result += " v ";
            cout << " v ";
        }
        result += simplified[i];
        cout << simplified[i];
    }

    cout << "\n\nИтоговая МДНФ: " << result << endl;

    cout << "\nСравнение с исходной СДНФ:\n";
    cout << "  СДНФ: " << minterms.size() << " минтермов\n";
    cout << "  МДНФ: " << simplified.size() << " импликантов\n";
    cout << "  Экономия: " << (minterms.size() - simplified.size()) << " элементов\n";

    cout << "=== ПОСТРОЕНИЕ МДНФ ЗАВЕРШЕНО ===\n";
    return result;
}