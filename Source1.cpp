#include "Header.h"

void CalcTree7() {
    using namespace std;

    cout << "\n ЗАДАНИЕ CalcTree7 " << endl;
    cout << "Замена поддеревьев с результатом 0-9 на их значения" << endl;

    Tree tree;
    cout << "\nВыберите способ ввода:" << endl;
    cout << "1. Из файла" << endl;
    cout << "2. С консоли" << endl;
    cout << "3. Случайное выражение" << endl;
    int choice = Check::checkTheNumberInRange("Ваш выбор: ", 1, 3);

    switch (choice) {
    case 1: {
        string filename;
        cout << "Введите имя файла: ";
        cin >> filename;
        cin.ignore(10000, '\n');
        tree.buildFromPrefixFile(filename);
        break;
    }
    case 2:
        cin.ignore(10000, '\n');
        tree.buildFromPrefixConsole();
        break;
    case 3:
        tree.buildFromPrefixRandom();
        break;
    }

    if (!tree.getRoot()) {
        cout << "Ошибка: не удалось построить дерево" << endl;
        return;
    }

    // Вывод графического представления ДО преобразования

    cout << "ДО ПРЕОБРАЗОВАНИЯ:" << endl;
    tree.printTreeSideConsole();

    cout << "\nУказатель на корень ДО преобразования: " << tree.getRoot() << endl;
    tree.printRootAddress();

    cout << "\nПрефиксная форма: " << tree.getPrefixForm() << endl;
    cout << "\nЗначение выражения: " << tree.evaluate(0) << endl;

    // ПРЕОБРАЗОВАНИЕ
    tree.simplifyToDigits();

    // Вывод графического представления ПОСЛЕ преобразования
    cout << "ПОСЛЕ ПРЕОБРАЗОВАНИЯ:" << endl;
    tree.printTreeSideConsole();

    cout << "\nУказатель на корень ПОСЛЕ преобразования: " << tree.getRoot() << endl;
    tree.printRootAddress();

    cout << "\nПрефиксная форма: " << tree.getPrefixForm() << endl;
    cout << "\nЗначение выражения: " << tree.evaluate(0) << endl;

}


void CalcTree25() {
    using namespace std;

    cout << "\n ЗАДАНИЕ CalcTree25 " << endl;
    cout << "Замена поддеревьев без переменной x на их значения" << endl;
    Tree tree;

    cout << "\nВыберите способ ввода:" << endl;
    cout << "1. Из файла" << endl;
    cout << "2. С консоли" << endl;
    cout << "3. Случайное выражение" << endl;
    int choice = Check::checkTheNumberInRange("Ваш выбор: ", 1, 3);

    switch (choice) {
    case 1: {
        string filename;
        cout << "Введите имя входного файла: ";
        cin >> filename;
        cin.ignore(10000, '\n');
        tree.buildFromInfixFile(filename);
        break;
    }
    case 2:
        cin.ignore(10000, '\n');
        tree.buildFromInfixConsole();
        break;
    case 3:
        tree.buildFromInfixRandom();
        break;
    }

    if (!tree.getRoot()) {
        cout << "Ошибка: не удалось построить дерево" << endl;
        return;
    }

    int x = Check::checkTheNumberSimple("\nВведите значение переменной x: ");

    int result = tree.evaluate(x);
    cout << "\nЗначение выражения при x = " << x << " = " << result << endl;

    // Вывод графического представления ДО преобразования
    cout << "ДО ПРЕОБРАЗОВАНИЯ:" << endl;
    tree.printTreeSideConsole();

    cout << "\nУказатель на корень ДО преобразования: " << tree.getRoot() << endl;
    tree.printRootAddress();

    cout << "Инфиксная форма: " << tree.getInfixForm() << endl;

    // ПРЕОБРАЗОВАНИЕ
    tree.simplifyWithoutVariable();

    // Вывод графического представления ПОСЛЕ преобразования
    cout << "ПОСЛЕ ПРЕОБРАЗОВАНИЯ:" << endl;
    tree.printTreeSideConsole();

    cout << "\nУказатель на корень ПОСЛЕ преобразования: " << tree.getRoot() << endl;
    tree.printRootAddress();

    cout << "Инфиксная форма: " << tree.getInfixForm() << endl;

    // Вычисление значения после преобразования
    int resultAfter = tree.evaluate(x);
    cout << "\nЗначение после преобразования при x = " << x << " = " << resultAfter << endl;

    // Сохранение в файл
    string FN2;
    cout << "\nВведите имя выходного файла: ";
    cin >> FN2;

    tree.saveResult(FN2, result);
    tree.printTreeSideFile(FN2, 8);

    cout << "\nРезультат сохранен в файл. " << endl;
}