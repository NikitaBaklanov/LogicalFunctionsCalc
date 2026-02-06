#include "pch.h"
#include "../src/logic_formula.h"
#include <sstream>
#include <random>
#include <string>

using namespace std;

// Вспомогательный класс для захвата вывода
class CaptureCout {
    stringstream buffer;
    streambuf* old;
public:
    CaptureCout() : old(cout.rdbuf(buffer.rdbuf())) {}
    string str() { return buffer.str(); }
    ~CaptureCout() { cout.rdbuf(old); }
};

// Вспомогательный класс для симуляции ввода
class SimulateCin {
    stringstream input;
    streambuf* old;
public:
    SimulateCin(const string& data) : input(data), old(cin.rdbuf(input.rdbuf())) {}
    ~SimulateCin() { cin.rdbuf(old); }
};

// Тесты для конструктора
TEST(LogicFormulaTest, Constructor) {
    LogicFormula lf(3);
    SUCCEED(); // Просто проверяем, что создается без исключений
}

// Тесты для ручного ввода таблицы
TEST(LogicFormulaTest, ManualInputValid) {
    // Симулируем ввод для n=2
    string input = "0 0 0\n0 1 1\n1 0 1\n1 1 0\n";
    SimulateCin sim(input);

    LogicFormula lf(2);
    CaptureCout cap;
    lf.setTableManually();

    SUCCEED();
}

// Тесты для случайной генерации
TEST(LogicFormulaTest, RandomGeneration) {
    LogicFormula lf(3);
    CaptureCout cap;

    lf.setTableRandom();

    string output = cap.str();
    EXPECT_TRUE(output.find("ГЕНЕРАЦИЯ СЛУЧАЙНОЙ ТАБЛИЦЫ") != string::npos);
}

// Тесты для вывода таблицы
TEST(LogicFormulaTest, PrintTable) {
    LogicFormula lf(2);

    // Сначала установим таблицу
    string input = "0 0 0\n0 1 1\n1 0 1\n1 1 0\n";
    {
        SimulateCin sim(input);
        lf.setTableManually();
    }

    CaptureCout cap;
    lf.printTable();

    string output = cap.str();
    EXPECT_TRUE(output.find("ТАБЛИЦА ИСТИННОСТИ") != string::npos);
    EXPECT_TRUE(output.find("x y f") != string::npos);
}

// Тесты для СДНФ
TEST(LogicFormulaTest, BuildSDNF_AllZeros) {
    LogicFormula lf(2);

    string input = "0 0 0\n0 1 0\n1 0 0\n1 1 0\n";
    {
        SimulateCin sim(input);
        lf.setTableManually();
    }

    CaptureCout cap;
    string result = lf.buildSDNF();

    EXPECT_EQ(result, "0");
    EXPECT_TRUE(cap.str().find("СДНФ = 0") != string::npos);
}

TEST(LogicFormulaTest, BuildSDNF_AllOnes) {
    LogicFormula lf(2);

    string input = "0 0 1\n0 1 1\n1 0 1\n1 1 1\n";
    {
        SimulateCin sim(input);
        lf.setTableManually();
    }

    CaptureCout cap;
    string result = lf.buildSDNF();

    // Ожидаем все возможные конъюнкции
    EXPECT_TRUE(result.find("!x&!y") != string::npos);
    EXPECT_TRUE(result.find("!x&y") != string::npos);
    EXPECT_TRUE(result.find("x&!y") != string::npos);
    EXPECT_TRUE(result.find("x&y") != string::npos);
}

TEST(LogicFormulaTest, BuildSDNF_NormalCase) {
    LogicFormula lf(2);

    string input = "0 0 0\n0 1 1\n1 0 1\n1 1 0\n";
    {
        SimulateCin sim(input);
        lf.setTableManually();
    }

    CaptureCout cap;
    string result = lf.buildSDNF();

    EXPECT_TRUE(result.find("!x&y") != string::npos);
    EXPECT_TRUE(result.find("x&!y") != string::npos);
    EXPECT_TRUE(result.find(" v ") != string::npos);
}

// Тесты для СКНФ
TEST(LogicFormulaTest, BuildSKNF_AllZeros) {
    LogicFormula lf(2);

    string input = "0 0 0\n0 1 0\n1 0 0\n1 1 0\n";
    {
        SimulateCin sim(input);
        lf.setTableManually();
    }

    CaptureCout cap;
    string result = lf.buildSKNF();

    EXPECT_TRUE(result.find("(x v y)") != string::npos ||
        result.find("(x v !y)") != string::npos ||
        result.find("(!x v y)") != string::npos ||
        result.find("(!x v !y)") != string::npos);
}

TEST(LogicFormulaTest, BuildSKNF_AllOnes) {
    LogicFormula lf(2);

    string input = "0 0 1\n0 1 1\n1 0 1\n1 1 1\n";
    {
        SimulateCin sim(input);
        lf.setTableManually();
    }

    CaptureCout cap;
    string result = lf.buildSKNF();

    EXPECT_EQ(result, "1");
}

// Тесты для МДНФ
TEST(LogicFormulaTest, BuildMDNF_AllZeros) {
    LogicFormula lf(2);

    string input = "0 0 0\n0 1 0\n1 0 0\n1 1 0\n";
    {
        SimulateCin sim(input);
        lf.setTableManually();
    }

    CaptureCout cap;
    string result = lf.buildMDNF();

    EXPECT_EQ(result, "0");
}

TEST(LogicFormulaTest, BuildMDNF_AllOnes) {
    LogicFormula lf(2);

    string input = "0 0 1\n0 1 1\n1 0 1\n1 1 1\n";
    {
        SimulateCin sim(input);
        lf.setTableManually();
    }

    CaptureCout cap;
    string result = lf.buildMDNF();

    EXPECT_EQ(result, "1");
}

TEST(LogicFormulaTest, BuildMDNF_Simplification) {
    LogicFormula lf(3);

    // Таблица для функции, где возможны упрощения
    string input =
        "0 0 0 0\n"
        "0 0 1 0\n"
        "0 1 0 0\n"
        "0 1 1 1\n"
        "1 0 0 0\n"
        "1 0 1 1\n"
        "1 1 0 1\n"
        "1 1 1 1\n";

    {
        SimulateCin sim(input);
        lf.setTableManually();
    }

    CaptureCout cap;
    string result = lf.buildMDNF();

    string output = cap.str();
    EXPECT_TRUE(output.find("УПРОЩЕНИЕ МДНФ") != string::npos);
    EXPECT_TRUE(!result.empty());
}

// Тест на обработку некорректного количества переменных
TEST(LogicFormulaTest, InvalidVariableCount) {
    // Тест проверяет, что логика проверки n в main работает
    // В классе нет проверки, поэтому этот тест проверяет только компиляцию
    SUCCEED();
}

// Основная функция для запуска тестов
int main(int argc, char** argv) {
    setlocale(LC_ALL, "Russian");
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}