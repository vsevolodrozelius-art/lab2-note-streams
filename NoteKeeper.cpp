#include "NoteKeeper.h"
#include <iostream>
#include <limits>

void NoteKeeper::resize() {
    int newCap = (capacity == 0) ? 2 : capacity * 2;
    NOTE** newItems = new NOTE*[newCap];
    for (int i = 0; i < size; ++i) {
        newItems[i] = items[i];
    }
    delete[] items;
    items = newItems;
    capacity = newCap;
}

void NoteKeeper::clear() {
    for (int i = 0; i < size; ++i) {
        delete items[i];
    }
    delete[] items;
    items = nullptr;
    size = 0;
    capacity = 0;
}

NoteKeeper::NoteKeeper() : items(nullptr), size(0), capacity(0) {
    std::cout << "[LOG] Вызван конструктор по умолчанию NoteKeeper\n";
}

NoteKeeper::NoteKeeper(int initCapacity) : size(0) {
    std::cout << "[LOG] Вызван конструктор с параметрами NoteKeeper\n";
    if (initCapacity <= 0) throw CustomException("Вместимость должна быть > 0!");
    capacity = initCapacity;
    items = new NOTE*[capacity];
}

NoteKeeper::NoteKeeper(const NoteKeeper& other) : size(other.size), capacity(other.capacity) {
    std::cout << "[LOG] Вызван конструктор копирования NoteKeeper\n";
    if (capacity > 0) {
        items = new NOTE*[capacity];
        for (int i = 0; i < size; ++i) {
            items[i] = new NOTE(*other.items[i]);
        }
    } else {
        items = nullptr;
    }
}

NoteKeeper::~NoteKeeper() {
    std::cout << "[LOG] Вызван деструктор NoteKeeper\n";
    clear();
}

void NoteKeeper::addAt(NOTE* note, int position) {
    if (!note) throw CustomException("Попытка добавить пустой указатель!");
    if (position < 0 || position > size) {
        delete note;
        throw CustomException("Ошибка: позиция вставки вне допустимого диапазона!");
    }
    if (size >= capacity) resize();

    for (int i = size; i > position; --i) {
        items[i] = items[i - 1];
    }
    items[position] = note;
    ++size;
}

void NoteKeeper::removeAt(int index) {
    if (index < 0 || index >= size) {
        throw CustomException("Ошибка удаления: индекс вне диапазона!");
    }
    delete items[index];
    for (int i = index; i < size - 1; ++i) {
        items[i] = items[i + 1];
    }
    --size;
}

void NoteKeeper::editAt(int index) {
    if (index < 0 || index >= size) {
        throw CustomException("Ошибка редактирования: неверный индекс!");
    }
    int choice;
    std::cout << "Что изменить?\n1. Фамилию и имя\n2. Номер телефона\n3. Дату рождения\nВыбор: ";
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw CustomException("Некорректный выбор!");
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (choice == 1) {
        std::string name;
        std::cout << "Новые фамилия и имя: ";
        std::getline(std::cin, name);
        items[index]->setFullName(name);
    } else if (choice == 2) {
        std::string phone;
        std::cout << "Новый номер телефона: ";
        std::getline(std::cin, phone);
        items[index]->setPhoneNumber(phone);
    } else if (choice == 3) {
        int d, m, y;
        std::cout << "Новая дата рождения (день месяц год): ";
        if (!(std::cin >> d >> m >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            throw CustomException("Ошибка ввода даты!");
        }
        items[index]->setBirthDate(d, m, y);
    } else {
        throw CustomException("Неверный номер поля!");
    }
}

void NoteKeeper::sortByBirthDate() {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            if (items[j + 1]->isEarlierThan(*items[j])) {
                NOTE* temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
}

void NoteKeeper::findByPhone(const std::string& phone) const {
    bool found = false;
    for (int i = 0; i < size; ++i) {
        if (items[i]->getPhoneNumber() == phone) {
            std::cout << "Найдена запись: " << *items[i] << "\n";
            found = true;
        }
    }
    if (!found) {
        std::cout << "Человек с номером телефона \"" << phone << "\" не найден.\n";
    }
}

void NoteKeeper::printAll() const {
    if (size == 0) {
        std::cout << "Список записей NOTE пуст.\n";
        return;
    }
    std::cout << "\n=== СПИСОК ЗАПИСЕЙ NOTE (Всего: " << size << ") ===\n";
    for (int i = 0; i < size; ++i) {
        std::cout << "[" << i + 1 << "] " << *items[i] << "\n";
    }
}

NoteKeeper& NoteKeeper::operator+=(NOTE* note) {
    addAt(note, size);
    sortByBirthDate();
    return *this;
}

NOTE* NoteKeeper::operator[](int index) const {
    if (index < 0 || index >= size) {
        throw CustomException("Индекс вышел за границы массива!");
    }
    return items[index];
}
