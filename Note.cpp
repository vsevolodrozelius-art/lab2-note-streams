#include "Note.h"
#include <limits>
#include <iomanip>

void NOTE::validateDate(int day, int month, int year) const {
    if (year < 1900 || year > 2026)
        throw CustomException("Ошибка: некорректный год рождения (допустимо 1900-2026)!");
    if (month < 1 || month > 12)
        throw CustomException("Ошибка: месяц должен быть от 1 до 12!");
    if (day < 1 || day > 31)
        throw CustomException("Ошибка: день должен быть от 1 до 31!");
}

NOTE::NOTE() : fullName("Неизвестно"), phoneNumber("Нет") {
    std::cout << "[LOG] Вызван конструктор по умолчанию NOTE\n";
    birthDate = new int[3]{1, 1, 2000};
}

NOTE::NOTE(const std::string& name, const std::string& phone, int day, int month, int year) {
    std::cout << "[LOG] Вызван конструктор с параметрами NOTE\n";
    birthDate = new int[3];
    try {
        setFullName(name);
        setPhoneNumber(phone);
        setBirthDate(day, month, year);
    } catch (...) {
        delete[] birthDate;
        throw;
    }
}

NOTE::NOTE(const NOTE& other) : fullName(other.fullName), phoneNumber(other.phoneNumber) {
    std::cout << "[LOG] Вызван конструктор копирования NOTE\n";
    birthDate = new int[3];
    for (int i = 0; i < 3; ++i) {
        birthDate[i] = other.birthDate[i];
    }
}

NOTE::~NOTE() {
    std::cout << "[LOG] Вызван деструктор NOTE (" << fullName << ")\n";
    delete[] birthDate;
}

NOTE& NOTE::operator=(const NOTE& other) {
    if (this != &other) {
        fullName = other.fullName;
        phoneNumber = other.phoneNumber;
        for (int i = 0; i < 3; ++i) {
            birthDate[i] = other.birthDate[i];
        }
    }
    return *this;
}

void NOTE::setFullName(const std::string& name) {
    if (name.empty()) throw CustomException("Ошибка: фамилия и имя не могут быть пустыми!");
    fullName = name;
}

void NOTE::setPhoneNumber(const std::string& phone) {
    if (phone.empty()) throw CustomException("Ошибка: номер телефона не может быть пустым!");
    phoneNumber = phone;
}

void NOTE::setBirthDate(int day, int month, int year) {
    validateDate(day, month, year);
    birthDate[0] = day;
    birthDate[1] = month;
    birthDate[2] = year;
}

bool NOTE::isEarlierThan(const NOTE& other) const {
    if (birthDate[2] != other.birthDate[2]) return birthDate[2] < other.birthDate[2];
    if (birthDate[1] != other.birthDate[1]) return birthDate[1] < other.birthDate[1];
    return birthDate[0] < other.birthDate[0];
}

std::ostream& operator<<(std::ostream& out, const NOTE& note) {
    out << "ФИ: " << note.fullName
        << " | Тел.: " << note.phoneNumber
        << " | Дата рождения: "
        << std::setfill('0') << std::setw(2) << note.birthDate[0] << "."
        << std::setfill('0') << std::setw(2) << note.birthDate[1] << "."
        << note.birthDate[2];
    return out;
}

std::istream& operator>>(std::istream& in, NOTE& note) {
    std::string name, phone;
    int d, m, y;

    std::cout << "Введите фамилию и имя: ";
    std::getline(in >> std::ws, name);
    note.setFullName(name);

    std::cout << "Введите номер телефона: ";
    std::getline(in, phone);
    note.setPhoneNumber(phone);

    std::cout << "Введите дату рождения (день месяц год через пробел): ";
    if (!(in >> d >> m >> y)) {
        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw CustomException("Ошибка ввода даты: ожидались три целых числа!");
    }
    note.setBirthDate(d, m, y);
    return in;
}
