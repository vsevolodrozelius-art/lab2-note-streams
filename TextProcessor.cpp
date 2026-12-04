#include "TextProcessor.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>

TextProcessor::TextProcessor() : filename("input.txt") {
    std::cout << "[LOG] Вызван конструктор по умолчанию TextProcessor\n";
}

TextProcessor::TextProcessor(const std::string& fname) {
    std::cout << "[LOG] Вызван конструктор с параметрами TextProcessor\n";
    setFilename(fname);
}

TextProcessor::TextProcessor(const TextProcessor& other) : filename(other.filename) {
    std::cout << "[LOG] Вызван конструктор копирования TextProcessor\n";
}

TextProcessor::~TextProcessor() {
    std::cout << "[LOG] Вызван деструктор TextProcessor\n";
}

void TextProcessor::setFilename(const std::string& fname) {
    if (fname.empty()) throw CustomException("Ошибка: имя файла не может быть пустым!");
    filename = fname;
}

bool TextProcessor::isSentenceEnd(char ch) {
    return ch == '.' || ch == '!' || ch == '?';
}

bool TextProcessor::startsWithDashAfterSpaces(const std::string& sentence) {
    size_t i = 0;
    while (i < sentence.size() && std::isspace(static_cast<unsigned char>(sentence[i]))) {
        ++i;
    }
    if (i >= sentence.size()) return false;

    // Проверка на обычный ASCII-дефис/минус '-'
    if (sentence[i] == '-') return true;

    // Проверка на длинное тире '—' (E2 80 94) и среднее тире '–' (E2 80 93) в кодировке UTF-8
    if (i + 2 < sentence.size() &&
        static_cast<unsigned char>(sentence[i]) == 0xE2 &&
        static_cast<unsigned char>(sentence[i + 1]) == 0x80 &&
        (static_cast<unsigned char>(sentence[i + 2]) == 0x93 ||
         static_cast<unsigned char>(sentence[i + 2]) == 0x94)) {
        return true;
    }

    return false;
}

void TextProcessor::printDashSentences() const {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw CustomException("Не удалось открыть файл: " + filename);
    }

    // Считываем содержимое файла в строковый поток std::stringstream
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    std::string text = buffer.str();
    if (text.empty()) {
        std::cout << "Файл пуст.\n";
        return;
    }

    std::cout << "\n=== ПРЕДЛОЖЕНИЯ, НАЧИНАЮЩИЕСЯ С ТИРЕ ===\n";
    std::string currentSentence;
    int foundCount = 0;

    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        currentSentence += ch;

        if (isSentenceEnd(ch)) {
            if (startsWithDashAfterSpaces(currentSentence)) {
                size_t start = 0;
                while (start < currentSentence.size() &&
                       std::isspace(static_cast<unsigned char>(currentSentence[start]))) {
                    ++start;
                }
                std::cout << (++foundCount) << ". " << currentSentence.substr(start) << "\n";
            }
            currentSentence.clear();
        }
    }

    // Проверка остатка текста без завершающего знака препинания в конце файла
    if (!currentSentence.empty() && startsWithDashAfterSpaces(currentSentence)) {
        size_t start = 0;
        while (start < currentSentence.size() &&
               std::isspace(static_cast<unsigned char>(currentSentence[start]))) {
            ++start;
        }
        std::cout << (++foundCount) << ". " << currentSentence.substr(start) << "\n";
    }

    if (foundCount == 0) {
        std::cout << "Предложений, начинающихся с тире, не найдено.\n";
    }
}
