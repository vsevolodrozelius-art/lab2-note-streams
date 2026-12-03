#pragma once
#include <string>

class CustomException {
private:
    std::string message;
public:
    explicit CustomException(const std::string& msg) : message(msg) {}
    const char* what() const { return message.c_str(); }
};
