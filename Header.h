#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <windows.h>
#include <algorithm>
#include <climits>
#include <stack>
#include <queue>
#include <cmath>
#include <map>
#include <cctype>
#include <iomanip>
#include <sstream>

// Узел дерева выражений
class Node {
public:
    int value;      // Для чисел: значение, для операций: -1,-2,-3,-4,-5,-6
    char op;        // Операция: '+', '-', '*', '/', '%', '^'
    bool isOperator;
    bool isVariable;
    Node* left;
    Node* right;

    Node(int val);
    Node(char operation);
    Node(const Node& other);
    ~Node();

    bool isLeaf() const;
    std::string toString() const;
};

// Класс дерева выражений
class Tree {
public:
    Tree();
    Tree(const Tree& other);
    ~Tree();

    Tree& operator=(const Tree& other);

    // ТРИ СПОСОБА ВВОДА ДЛЯ ПРЕФИКСНОЙ ФОРМЫ (CalcTree7)
    void buildFromPrefixFile(const std::string& filename);
    void buildFromPrefixConsole();
    void buildFromPrefixRandom();

    // ТРИ СПОСОБА ВВОДА ДЛЯ ИНФИКСНОЙ ФОРМЫ (CalcTree25)
    void buildFromInfixFile(const std::string& filename);
    void buildFromInfixConsole();
    void buildFromInfixRandom();

    // Вычисление значения выражения
    int evaluate(int x = 0);

    // Преобразование для CalcTree7: замена поддеревьев с результатом 0-9
    void simplifyToDigits();

    // Преобразование для CalcTree25: замена поддеревьев без переменной x
    void simplifyWithoutVariable();

    // Вывод графического представления дерева
    void printTreeSideConsole();
    void printTreeSideFile(const std::string& filename, int width = 8);

    // Вывод указателя на корень
    Node* getRoot();
    void printRootAddress();

    // Сохранение результата в файл
    void saveResult(const std::string& filename, int result);

    // Получение выражений в разных формах
    std::string getPrefixForm();
    std::string getPostfixForm();
    std::string getInfixForm();

private:
    Node* root;

    // Вспомогательные рекурсивные методы
    void deleteTree(Node* node);
    Node* copyTree(Node* node);
    void printTreeSideRecursive(Node* node, int level, std::ofstream& file, int width);
    void printTreeSideRecursiveConsole(Node* node, int level);
    int evaluateRecursive(Node* node, int x);
    Node* simplifyToDigitsRecursive(Node* node);
    Node* simplifyWithoutVariableRecursive(Node* node);
    bool hasVariable(Node* node);
    void getPrefixRecursive(Node* node, std::string& result);
    void getInfixRecursive(Node* node, std::string& result);

    Node* generateRandomPrefix(int maxDepth, int currentDepth);
    Node* generateRandomInfix(int maxDepth, int currentDepth);

    // Для построения из инфиксной формы
    int getPriority(char c);
    bool isOperator(char c);

    // Вспомогательные методы для парсинга
    Node* parsePrefix(std::istringstream& iss);
    Node* parseInfix(const std::string& expr, int& pos);
};

// Класс проверок
class Check {
public:
    static bool isLeaf(Node* node);
    static int checkTheNumberInRange(const std::string& prompt, int min_value, int max_value);
    static int checkTheNumberSimple(const std::string& prompt);
    static void checkTreeEmpty(Node* root);
    static char checkOperator(const std::string& prompt);
    static std::string getStringInput(const std::string& prompt);
};

// Основные функции заданий
void CalcTree7();
void CalcTree25();
void printCat();