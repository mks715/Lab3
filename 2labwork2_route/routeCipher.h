#pragma once
#include <string>
#include <stdexcept>

class cipher_error : public std::invalid_argument
{
public:
    explicit cipher_error(const std::string& what_arg)
        : std::invalid_argument(what_arg) {}

    explicit cipher_error(const char* what_arg)
        : std::invalid_argument(what_arg) {}
};

class routeCipher
{
private:
    int key;

    int getValidKey(int k);
    std::string getValidOpenText(const std::string& text);
    std::string getValidCipherText(const std::string& text);

public:
    explicit routeCipher(int k);

    std::string encrypt(const std::string& text);
    std::string decrypt(const std::string& text);
};
