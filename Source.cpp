#include "Header.h"

// класс Node 
Node::Node(int val) : value(val), op('\0'), isOperator(false), isVariable(false), left(nullptr), right(nullptr) {}

Node::Node(char operation) : value(0), op(operation), isOperator(true), isVariable(false), left(nullptr), right(nullptr) {
    if (operation == 'x') {
        isOperator = false;
        isVariable = true;
    }
}

Node::Node(const Node& other) : value(other.value), op(other.op),
isOperator(other.isOperator), isVariable(other.isVariable), left(nullptr), right(nullptr) {
    if (other.left) left = new Node(*other.left);
    if (other.right) right = new Node(*other.right);
}

Node::~Node() {}

bool Node::isLeaf() const {
    return !left && !right;
}

std::string Node::toString() const {
    if (isVariable) return "x";
    if (isOperator) return std::string(1, op);
    return std::to_string(value);
}

// класс Tree 
Tree::Tree() : root(nullptr) {}

Tree::Tree(const Tree& other) : root(nullptr) {
    if (other.root) root = copyTree(other.root);
}

Tree::~Tree() {
    deleteTree(root);
}

Tree& Tree::operator=(const Tree& other) {
    if (this != &other) {
        deleteTree(root);
        root = other.root ? copyTree(other.root) : nullptr;
    }
    return *this;
}

void Tree::deleteTree(Node* node) {
    if (!node) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

Node* Tree::copyTree(Node* node) {
    if (!node) return nullptr;
    Node* newNode;
    if (node->isOperator) {
        newNode = new Node(node->op);
    }
    else if (node->isVariable) {
        newNode = new Node('x');
    }
    else {
        newNode = new Node(node->value);
    }
    newNode->left = copyTree(node->left);
    newNode->right = copyTree(node->right);
    return newNode;
}

Node* Tree::getRoot() {
    return root;
}

void Tree::printRootAddress() {
    std::cout << "Указатель на корень дерева: " << root << std::endl;
    if (root) {
        std::cout << "Значение в корне: " << root->toString() << std::endl;
    }
}

//  для префиксной формы
Node* Tree::parsePrefix(std::istringstream& iss) {
    std::string token;
    if (!(iss >> token)) return nullptr;

    if (token == "+" || token == "-" || token == "*" || token == "/" || token == "%" || token == "^") {
        Node* node = new Node(token[0]);
        node->left = parsePrefix(iss);
        node->right = parsePrefix(iss);
        return node;
    }
    else {
        try {
            int val = std::stoi(token);
            if (val >= 0 && val <= 9) {
                return new Node(val);
            }
            else {
                std::cout << "Число должно быть от 0 до 9: " << val << std::endl;
                return nullptr;
            }
        }
        catch (...) {
            std::cout << "Некорректный токен: " << token << std::endl;
            return nullptr;
        }
    }
}


// Способ 1: Из файла
void Tree::buildFromPrefixFile(const std::string& filename) {
    using namespace std;

    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка: не удалось открыть файл " << filename << endl;
        return;
    }

    string expr;
    getline(file, expr);
    file.close();

    cout << "Выражение из файла: " << expr << endl;

    istringstream iss(expr);
    root = parsePrefix(iss);

    if (root) {
        cout << "Дерево успешно построено из префиксной формы" << endl;
    }
    else {
        cout << "Ошибка при построении дерева" << endl;
    }
}

// Способ 2: С консоли
void Tree::buildFromPrefixConsole() {
    using namespace std;

    string expr = Check::getStringInput("Введите выражение в префиксной форме (например: + 5 * x 3): ");

    istringstream iss(expr);
    root = parsePrefix(iss);

    if (root) {
        cout << "Дерево успешно построено из префиксной формы " << endl;
    }
    else {
        cout << "Ошибка при построении дерева" << endl;
    }
}

// Способ 3: Случайное выражение
Node* Tree::generateRandomPrefix(int maxDepth, int currentDepth) {

    if (currentDepth >= maxDepth) {
        return new Node(rand() % 10);
    }
    char ops[] = { '+', '-', '*', '/', '%', '^' };
    char op = ops[rand() % 6];
    Node* node = new Node(op);

    // Рекурсивно создаем левое и правое поддеревья
    node->left = generateRandomPrefix(maxDepth, currentDepth + 1);
    node->right = generateRandomPrefix(maxDepth, currentDepth + 1);

    return node;
}

void Tree::buildFromPrefixRandom() {
    using namespace std;

    srand((unsigned int)time(nullptr));

    int depth = Check::checkTheNumberInRange("Введите глубину дерева: ", 1, 10);

    root = generateRandomPrefix(depth, 1);

    cout << "Случайное выражение (префиксная форма): " << getPrefixForm() << endl;
    cout << "Инфиксная форма: " << getInfixForm() << endl;
    cout << "Дерево успешно построено из случайного выражения" << endl;
}


//  для инфиксной формы
bool Tree::isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^';
}

int Tree::getPriority(char c) {
    switch (c) {
    case '^': return 4;
    case '*': case '/': case '%': return 3;
    case '+': case '-': return 2;
    default: return 0;
    }
}

Node* Tree::parseInfix(const std::string& expr, int& pos) {
    std::stack<Node*> operands;
    std::stack<char> operators;

    auto applyOperator = [&]() {
        char op = operators.top(); operators.pop();
        Node* node = new Node(op);
        node->right = operands.top(); operands.pop();
        node->left = operands.top(); operands.pop();
        operands.push(node);
        };

    std::string tempExpr = expr;
    // Удаляем пробелы
    tempExpr.erase(std::remove_if(tempExpr.begin(), tempExpr.end(), ::isspace), tempExpr.end());

    for (int i = 0; i < tempExpr.length(); i++) {
        char c = tempExpr[i];

        if (isdigit(c)) {
            // Многозначное число
            int num = 0;
            while (i < tempExpr.length() && isdigit(tempExpr[i])) {
                num = num * 10 + (tempExpr[i] - '0');
                i++;
            }
            i--;
            operands.push(new Node(num));
        }
        else if (c == 'x') {
            operands.push(new Node('x'));
        }
        else if (c == '(') {
            operators.push(c);
        }
        else if (c == ')') {
            while (!operators.empty() && operators.top() != '(') {
                applyOperator();
            }
            if (!operators.empty()) operators.pop();
        }
        else if (isOperator(c)) {
            while (!operators.empty() && operators.top() != '(' &&
                (getPriority(operators.top()) > getPriority(c) ||
                    (getPriority(operators.top()) == getPriority(c) && c != '^'))) {
                applyOperator();
            }
            operators.push(c);
        }
    }

    while (!operators.empty()) {
        applyOperator();
    }
    if (!operands.empty()) {
        return operands.top();
    }
    return nullptr;
}
// Способ 1: Из файла
void Tree::buildFromInfixFile(const std::string& filename) {
    using namespace std;

    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка: не удалось открыть файл " << filename << endl;
        return;
    }

    string expr;
    getline(file, expr);
    file.close();

    cout << "Выражение из файла: " << expr << endl;

    int pos = 0;
    root = parseInfix(expr, pos);

    if (root) {
        cout << "Дерево успешно построено из инфиксной формы" << endl;
    }
    else {
        cout << "Ошибка при построении дерева" << endl;
    }
}

// Способ 2: С консоли
void Tree::buildFromInfixConsole() {
    using namespace std;

    string expr = Check::getStringInput("Введите выражение в инфиксной форме (например: (5+x)*(3-2)): ");

    int pos = 0;
    root = parseInfix(expr, pos);

    if (root) {
        cout << "Дерево успешно построено из инфиксной формы" << endl;
    }
    else {
        cout << "Ошибка при построении дерева" << endl;
    }
}

// Способ 3: Случайное выражение
Node* Tree::generateRandomInfix(int maxDepth, int currentDepth) {
    if (currentDepth >= maxDepth) {
        if (rand() % 3 == 0) {
            return new Node('x');
        }
        else {
            return new Node(1 + rand() % 30);
        }
    }

    char ops[] = { '+', '-', '*', '/', '%', '^' };
    char op = ops[rand() % 6];
    Node* node = new Node(op);

    // Рекурсивно создаем левое и правое поддеревья
    node->left = generateRandomInfix(maxDepth, currentDepth + 1);
    node->right = generateRandomInfix(maxDepth, currentDepth + 1);

    return node;
}

void Tree::buildFromInfixRandom() {
    using namespace std;

    srand((unsigned int)time(nullptr));

    int depth = Check::checkTheNumberInRange("Введите глубину дерева: ", 1, 10);
    root = generateRandomInfix(depth, 1);

    cout << "Случайное выражение (инфиксная форма): " << getInfixForm() << endl;
}

//  вычисление значения
int Tree::evaluate(int x) {
    return evaluateRecursive(root, x);
}

int Tree::evaluateRecursive(Node* node, int x) {
    if (!node) return 0;
    if (!node->isOperator && !node->isVariable) {
        return node->value;
    }
    if (node->isVariable) {
        return x;
    }
    // Рекурсивно вычисляем левое и правое поддеревья
    int leftVal = evaluateRecursive(node->left, x);
    int rightVal = evaluateRecursive(node->right, x);
    switch (node->op) {
    case '+':
        return leftVal + rightVal;
    case '-':
        return leftVal - rightVal;
    case '*':
        return leftVal * rightVal;
    case '/':
        if (rightVal == 0) {
            std::cout << "Ошибка: деление на ноль!" << std::endl;
            return 0;
        }
        return leftVal / rightVal;
    case '%':
        if (rightVal == 0) {
            std::cout << "Ошибка: деление на ноль!" << std::endl;
            return 0;
        }
        return leftVal % rightVal;
    case '^':
        return (int)pow(leftVal, rightVal);
    default:
        return 0;
    }
}

//  ПРЕОБРАЗОВАНИЕ ДЛЯ CALCTREE7 

void Tree::simplifyToDigits() {
    if (!root) return;
    root = simplifyToDigitsRecursive(root);
}

Node* Tree::simplifyToDigitsRecursive(Node* node) {
    if (!node) return nullptr;

    node->left = simplifyToDigitsRecursive(node->left);
    node->right = simplifyToDigitsRecursive(node->right);

    if (node->isOperator && node->left && node->right) {
        // Проверяем, что оба поддерева - числа
        bool leftIsNumber = !node->left->isOperator && !node->left->isVariable;
        bool rightIsNumber = !node->right->isOperator && !node->right->isVariable;

        if (leftIsNumber && rightIsNumber) {
            int val = evaluateRecursive(node, 0);
            if (val >= 0 && val <= 9) {
                Node* newNode = new Node(val);
                delete node;
                return newNode;
            }
        }
    }

    return node;
}

//  ПРЕОБРАЗОВАНИЕ ДЛЯ CALCTREE25 
bool Tree::hasVariable(Node* node) {
    if (!node) return false;
    if (node->isVariable) return true;
    return hasVariable(node->left) || hasVariable(node->right);
}

void Tree::simplifyWithoutVariable() {
    if (!root) return;
    root = simplifyWithoutVariableRecursive(root);
}

Node* Tree::simplifyWithoutVariableRecursive(Node* node) {
    if (!node) return nullptr;

    node->left = simplifyWithoutVariableRecursive(node->left);
    node->right = simplifyWithoutVariableRecursive(node->right);

    if (node->isOperator && !hasVariable(node)) {
        int val = evaluateRecursive(node, 0);
        Node* newNode = new Node(val);
        delete node;
        return newNode;
    }

    return node;
}

//  вывод
void Tree::printTreeSideConsole() {
    std::cout << "\nГрафическое представление дерева:\n";
    printTreeSideRecursiveConsole(root, 0);
}

void Tree::printTreeSideRecursiveConsole(Node* node, int level) {
    if (!node) return;

    printTreeSideRecursiveConsole(node->right, level + 1);

    for (int i = 1; i <= level; i++) {
        std::cout << "      ";
    }
    std::cout << std::right << std::setw(8) << node->toString() << std::endl;

    printTreeSideRecursiveConsole(node->left, level + 1);
}

void Tree::printTreeSideFile(const std::string& filename, int width) {
    std::ofstream file(filename, std::ios::app);
    if (!file.is_open()) return;

    file << "\nГрафическое представление дерева:\n";
    printTreeSideRecursive(root, 0, file, width);
    file.close();
}

void Tree::printTreeSideRecursive(Node* node, int level, std::ofstream& file, int width) {
    if (!node) return;

    printTreeSideRecursive(node->right, level + 1, file, width);

    for (int i = 0; i < level; i++) {
        file << std::string(width, ' ');
    }
    file << std::right << std::setw(width) << node->toString() << std::endl;

    printTreeSideRecursive(node->left, level + 1, file, width);
}

//  ПОЛУЧЕНИЕ ВЫРАЖЕНИЙ В РАЗНЫХ ФОРМАХ 
std::string Tree::getPrefixForm() {
    std::string result;
    getPrefixRecursive(root, result);
    return result;
}

void Tree::getPrefixRecursive(Node* node, std::string& result) {
    if (!node) return;
    result += node->toString() + " ";
    getPrefixRecursive(node->left, result);
    getPrefixRecursive(node->right, result);
}

std::string Tree::getInfixForm() {
    std::string result;
    getInfixRecursive(root, result);
    return result;
}

void Tree::getInfixRecursive(Node* node, std::string& result) {
    if (!node) return;

    if (node->isOperator) {
        result += "(";
        getInfixRecursive(node->left, result);
        result += " " + node->toString() + " ";
        getInfixRecursive(node->right, result);
        result += ")";
    }
    else {
        result += node->toString();
    }
}

void Tree::saveResult(const std::string& filename, int result) {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    file << "Результат вычисления выражения: " << result << std::endl;
    file.close();
}

//  РЕАЛИЗАЦИЯ КЛАССА ПРОВЕРОК 
bool Check::isLeaf(Node* node) {
    return node && !node->left && !node->right;
}

int Check::checkTheNumberInRange(const std::string& prompt, int min_value, int max_value) {
    using namespace std;
    int value;
    bool valid_input = false;
    string input;

    do {
        cout << prompt;
        getline(cin, input);
        if (input.empty()) {
            cout << "Ошибка: ввод не может быть пустым" << endl;
            continue;
        }

        bool is_valid = true;
        for (char c : input) {
            if (!isdigit(c) && c != '-') {
                is_valid = false;
                break;
            }
        }

        if (!is_valid) {
            cout << "Ошибка: введите целое число" << endl;
            continue;
        }

        value = stoi(input);

        if (value < min_value || value > max_value) {
            cout << "Ошибка: число должно быть от " << min_value << " до " << max_value << endl;
        }
        else {
            valid_input = true;
        }

    } while (!valid_input);

    return value;
}

int Check::checkTheNumberSimple(const std::string& prompt) {
    using namespace std;
    int value;
    bool valid_input = false;
    string input;

    do {
        cout << prompt;
        getline(cin, input);

        if (input.empty()) {
            cout << "Ошибка: ввод не может быть пустым" << endl;
            continue;
        }

        bool is_valid = true;
        for (char c : input) {
            if (!isdigit(c) && c != '-') {
                is_valid = false;
                break;
            }
        }

        if (!is_valid) {
            cout << "Ошибка: введите целое число" << endl;
            continue;
        }

        value = stoi(input);
        valid_input = true;

    } while (!valid_input);

    return value;
}

void Check::checkTreeEmpty(Node* root) {
    using namespace std;
    if (!root) {
        cout << "Ошибка: дерево пустое" << endl;
    }
}

char Check::checkOperator(const std::string& prompt) {
    using namespace std;
    char op;
    string input;

    do {
        cout << prompt;
        getline(cin, input);
        if (input.empty()) {
            cout << "Ошибка: ввод не может быть пустым" << endl;
            continue;
        }
        op = input[0];
        if (op != '+' && op != '-' && op != '*' && op != '/' && op != '%' && op != '^') {
            cout << "Ошибка: введите операцию (+, -, *, /, %, ^)" << endl;
        }
        else {
            break;
        }
    } while (true);

    return op;
}

std::string Check::getStringInput(const std::string& prompt) {
    using namespace std;
    string input;
    cout << prompt;
    getline(cin, input);
    return input;
}

void printCat() {
    std::cout << "\n";
    std::cout << "  /\\_/\\  " << std::endl;
    std::cout << " ( o.o ) " << std::endl;
    std::cout << "  > ^ <  " << std::endl << std::endl;
}
