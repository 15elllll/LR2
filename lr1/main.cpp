#include <iostream>
#include <stdexcept>
#include <locale>
#include <string>
#include "database.h"

using namespace std;

void PrintHelp() {
    cout << "Использование:" << endl << endl;
    cout << "Доступные команды:" << endl;
    cout << "Массив: MPUSHTOEND, MPUSHTOINDEX, MGET, MDEL, MSET, MLENGTH" << endl;
    cout << "Односвязный список: FPUSHHEAD, FPUSHTAIL, FDELVALUE, FFIND, FGET" << endl;
    cout << "Двусвязный список: LPUSHHEAD, LPUSHTAIL, LGET" << endl;
    cout << "Стек: SPUSH, SPOP, SGET" << endl;
    cout << "Очередь: QPUSH, QPOP, QGET" << endl;
    cout << "АВЛ-Дерево: TINSERT, TDELETE, TSEARCH" << endl;
    cout << "Общие: PRINT" << endl;
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "Russian");
    Database db;
    InitDatabase(db);
    string currentFilename = "database.data";

    if (argc > 1) {
        for (int i = 1; i < argc; i++) {
            string arg = argv[i];
            if (arg == "--file" && i + 1 < argc) {
                currentFilename = argv[++i];
                LoadDatabaseFromFile(db, currentFilename); }
            else if (arg == "--query" && i + 1 < argc) {
                string query = argv[++i];
                if (query.length() >= 2 && query[0] == '\'' && query[query.length()-1] == '\'') {
                    query = query.substr(1, query.length()-2);
                }
                ProcessCommand(db, query);
                SaveDatabaseToFile(db, currentFilename);
                return 0;
            }
            else if (arg == "--help" || arg == "-h") {
                PrintHelp();
                return 0;
            }
        }
    }

    cout << "Система управления структурами данных запущена (Вариант: АВЛ-дерево)" << endl;
    cout << "Файл данных: " << currentFilename << endl;
    cout << "Введите команду или 'help' для справки, 'exit' для выхода:" << endl;
    LoadDatabaseFromFile(db, currentFilename);

    string command;
    while (true) {
        cout << "> ";
        getline(cin, command);
        if (command == "exit") break;
        else if (command == "help") PrintHelp();
        else if (!command.empty()) { try {
                ProcessCommand(db, command);
                SaveDatabaseToFile(db, currentFilename);
            }
            catch (const exception& e) {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
    }

    SaveDatabaseToFile(db, currentFilename);
    DestroyDatabase(db);
    cout << "Программа завершена" << endl;
    return 0;
}
