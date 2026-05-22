#include "Database.h"
#include <iostream>
#include <string>

void printMenu() {
    std::cout << "\n===== МЕНЮ =====\n"
              << "1. Показать все записи\n"
              << "2. Добавить запись\n"
              << "3. Удалить запись по индексу\n"
              << "4. Сортировка\n"
              << "5. Сохранить в файл\n"
              << "6. Загрузить из файла\n"
              << "0. Выход\n"
              << "================\n"
              << "Выбор: ";
}

void sortMenu(Database& db) {
    std::cout << "\nСортировать по:\n"
              << "  1. Имени\n"
              << "  2. Возрасту\n"
              << "  3. Среднему баллу (GPA)\n"
              << "Поле: ";
    int field;
    std::cin >> field;

    std::cout << "Направление: 1 — по возрастанию, 2 — по убыванию: ";
    int dir;
    std::cin >> dir;
    bool asc = (dir == 1);

    switch (field) {
        case 1: db.sortByName(asc); break;
        case 2: db.sortByAge(asc);  break;
        case 3: db.sortByGpa(asc);  break;
        default: std::cout << "Неверный выбор\n"; return;
    }
    std::cout << "Отсортировано!\n";
    db.print();
}

int main(int argc, char* argv[]) {
    Database db;

    // Параметр командной строки — файл
    if (argc > 1) {
        db.loadFromFile(argv[1]);
    }

    int choice = -1;
    while (choice != 0) {
        printMenu();
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Некорректный ввод\n";
            continue;
        }

        switch (choice) {
        case 1:
            db.print();
            break;

        case 2: {
            Student s;
            std::cin.ignore();
            std::cout << "Имя: ";
            std::getline(std::cin, s.name);
            std::cout << "Возраст: ";
            std::cin >> s.age;
            std::cout << "Средний балл (GPA): ";
            std::cin >> s.gpa;
            db.add(s);
            std::cout << "Добавлено!\n";
            break;
        }

        case 3: {
            std::cout << "Индекс для удаления: ";
            size_t idx;
            std::cin >> idx;
            try {
                db.removeAt(idx);
                std::cout << "Удалено!\n";
            } catch (const std::out_of_range& e) {
                std::cout << "Ошибка: " << e.what() << "\n";
            }
            break;
        }

        case 4:
            sortMenu(db);
            break;

        case 5: {
            std::cin.ignore();
            std::cout << "Имя файла для сохранения: ";
            std::string fn;
            std::getline(std::cin, fn);
            db.saveToFile(fn);
            break;
        }

        case 6: {
            std::cin.ignore();
            std::cout << "Имя файла для загрузки: ";
            std::string fn;
            std::getline(std::cin, fn);
            db.loadFromFile(fn);
            break;
        }

        case 0:
            std::cout << "Выход.\n";
            break;

        default:
            std::cout << "Неверный пункт меню\n";
        }
    }

    return 0;
}
