#pragma once
#include <iostream>
#include <string>
#include "CustomException.h"

class NOTE {
private:
    std::string fullName;
    std::string phoneNumber;
    int* birthDate; // Динамический массив из 3 чисел: [0]-день, [1]-месяц, [2]-год

    void validateDate(int day, int month, int year) const;

public:
    NOTE();
    NOTE(const std::string& name, const std::string& phone, int day, int month, int year);
    NOTE(const NOTE& other);
    ~NOTE();

    NOTE& operator=(const NOTE& other);

    // Getters & Setters
    std::string getFullName() const { return fullName; }
    void setFullName(const std::string& name);

    std::string getPhoneNumber() const { return phoneNumber; }
    void setPhoneNumber(const std::string& phone);

    int getDay() const { return birthDate[0]; }
    int getMonth() const { return birthDate[1]; }
    int getYear() const { return birthDate[2]; }
    void setBirthDate(int day, int month, int year);

    // Сравнение дат рождения для упорядочивания
    bool isEarlierThan(const NOTE& other) const;

    // Перегрузка операторов извлечения и вставки
    friend std::ostream& operator<<(std::ostream& out, const NOTE& note);
    friend std::istream& operator>>(std::istream& in, NOTE& note);
};
