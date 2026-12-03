#pragma once
#include "Note.h"
#include "CustomException.h"

class NoteKeeper {
private:
    NOTE** items;
    int size;
    int capacity;

    void resize();
    void clear();

public:
    NoteKeeper();
    explicit NoteKeeper(int initCapacity);
    NoteKeeper(const NoteKeeper& other);
    ~NoteKeeper();

    int getSize() const { return size; }

    void addAt(NOTE* note, int position); // Добавление на любую позицию
    void removeAt(int index);             // Удаление любого объекта
    void editAt(int index);               // Редактирование любой записи
    void sortByBirthDate();               // Упорядочивание по датам дней рождения
    void findByPhone(const std::string& phone) const;
    void printAll() const;

    NoteKeeper& operator+=(NOTE* note);
    NOTE* operator[](int index) const;
};
