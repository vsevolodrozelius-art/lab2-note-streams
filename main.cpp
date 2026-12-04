#include <iostream>
#include <limits>
#include <windows.h>
#include "NoteKeeper.h"
#include "TextProcessor.h"
#include "CustomException.h"

void showMenu() {
    std::cout << "\n========== ЛАБОРАТОРНАЯ РАБОТА №2 (ВАРИАНТ 12) ==========\n"
              << "--- Часть 1. Стандартные потоки (класс NOTE) ---\n"
              << "1. Добавить запись NOTE (с автосортировкой по дате рождения)\n"
              << "2. Добавить запись NOTE на указанную позицию\n"
              << "3. Показать все записи NOTE\n"
              << "4. Редактировать запись NOTE\n"
              << "5. Удалить запись NOTE\n"
              << "6. Найти человека по номеру телефона\n"
              << "7. Упорядочить записи по дате рождения\n"
              << "--- Часть 2. Файловые и строковые потоки ---\n"
              << "8. Вывести из файла предложения, начинающиеся с тире\n"
              << "0. Выход\n"
              << "Выберите пункт меню: ";
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    NoteKeeper book;
    int choice = -1;

    while (choice != 0) {
        showMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка: введите номер пункта меню!\n";
            continue;
        }

        try {
            switch (choice) {
                case 1: {
                    NOTE* n = new NOTE();
                    std::cin >> *n;
                    book += n;
                    std::cout << "Запись добавлена и отсортирована!\n";
                    break;
                }
                case 2: {
                    int pos;
                    std::cout << "Введите позицию для вставки (от 1 до " << book.getSize() + 1 << "): ";
                    if (!(std::cin >> pos)) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        throw CustomException("Некорректный номер позиции!");
                    }
                    NOTE* n = new NOTE();
                    std::cin >> *n;
                    book.addAt(n, pos - 1);
                    std::cout << "Запись вставлена на позицию " << pos << "!\n";
                    break;
                }
                case 3:
                    book.printAll();
                    break;
                case 4: {
                    book.printAll();
                    if (book.getSize() > 0) {
                        int idx;
                        std::cout << "Введите номер записи для редактирования: ";
                        std::cin >> idx;
                        book.editAt(idx - 1);
                        std::cout << "Запись обновлена!\n";
                    }
                    break;
                }
                case 5: {
                    book.printAll();
                    if (book.getSize() > 0) {
                        int idx;
                        std::cout << "Введите номер записи для удаления: ";
                        std::cin >> idx;
                        book.removeAt(idx - 1);
                        std::cout << "Запись удалена!\n";
                    }
                    break;
                }
                case 6: {
                    std::string phone;
                    std::cout << "Введите номер телефона для поиска: ";
                    std::getline(std::cin >> std::ws, phone);
                    book.findByPhone(phone);
                    break;
                }
                case 7:
                    book.sortByBirthDate();
                    std::cout << "Записи упорядочены по датам рождения!\n";
                    book.printAll();
                    break;
                case 8: {
                    std::string fname;
                    std::cout << "Введите имя текстового файла (например, text.txt): ";
                    std::getline(std::cin >> std::ws, fname);
                    TextProcessor processor(fname);
                    processor.printDashSentences();
                    break;
                }
                case 0:
                    std::cout << "Завершение работы...\n";
                    break;
                default:
                    std::cout << "Неизвестный пункт меню!\n";
            }
        } catch (const CustomException& ex) {
            std::cerr << "\n[ИСКЛЮЧЕНИЕ]: " << ex.what() << "\n";
        } catch (...) {
            std::cerr << "\n[ОШИБКА]: Неизвестное исключение!\n";
        }
    }

    return 0;
}
