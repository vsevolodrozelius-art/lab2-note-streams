#pragma once
#include <string>
#include "CustomException.h"

class TextProcessor {
private:
    std::string filename;

    static bool isSentenceEnd(char ch);
    static bool startsWithDashAfterSpaces(const std::string& sentence);

public:
    TextProcessor();
    explicit TextProcessor(const std::string& fname);
    TextProcessor(const TextProcessor& other);
    ~TextProcessor();

    std::string getFilename() const { return filename; }
    void setFilename(const std::string& fname);

    void printDashSentences() const;
};
