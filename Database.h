#ifndef DATABASE_H
#define DATABASE_H

#include "Student.h"
#include <vector>
#include <string>

class Database {
private:
    std::vector<Student> data;

public:
    // Доступ по индексу — operator[]
    Student& operator[](size_t index);
    const Student& operator[](size_t index) const;

    size_t size() const;
    bool empty() const;

    // Вставка в конец
    void add(const Student& s);

    // Удаление по индексу
    void removeAt(size_t index);

    // Сортировки (std::sort + компараторы)
    void sortByName(bool ascending = true);
    void sortByAge(bool ascending = true);
    void sortByGpa(bool ascending = true);

    // Вывод в виде таблицы
    void print() const;

    // Файловый ввод/вывод
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    const std::vector<Student>& getData() const;
};

#endif // DATABASE_H
