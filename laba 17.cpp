#include "Header.h"
int main() {
    using namespace std;

    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    int choice;
    while (true) {
        cout << "   ЛАБОРАТОРНАЯ РАБОТА 17 " << endl;
        cout << "1. CalcTree7 - Префиксная форма (замена поддеревьев 0-9)" << endl;
        cout << "2. CalcTree25 - Инфиксная форма (замена поддеревьев без x)" << endl;
        cout << "0. Выход" << endl;

        choice = Check::checkTheNumberInRange("Выберите задание: ", 0, 2);
        cin.ignore(10000, '\n');

        switch (choice) {
        case 1:
            CalcTree7();
            printCat();
            break;
        case 2:
            CalcTree25();
            printCat(); 
            break;
        case 0:
            cout << "\n Спасибо за внимание! До свидания! " << endl;
            printCat();
            return 0;
        default:
            cout << "Неверный выбор! Попробуйте снова." << endl;
        }
    }

    return 0;
}