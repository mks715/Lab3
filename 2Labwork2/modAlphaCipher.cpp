#include <locale>
#include <codecvt>
#include <string>
#include "modAlphaCipher.h"

modAlphaCipher::modAlphaCipher(const std::string& skey)
{
    numAlpha = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";

    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;

    for (unsigned i = 0; i < numAlpha.size(); i++) {
        alphaNum[numAlpha[i]] = i;
    }

    key = convert(converter.from_bytes(getValidKey(skey)));
}

std::string modAlphaCipher::encrypt(const std::string& open_text)
{
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;

    std::vector<int> work =
        convert(converter.from_bytes(getValidOpenText(open_text)));

    for (unsigned i = 0; i < work.size(); i++) {
        work[i] = (work[i] + key[i % key.size()])
                  % alphaNum.size();
    }

    return converter.to_bytes(convert(work));
}

std::string modAlphaCipher::decrypt(const std::string& cipher_text)
{
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;

    std::vector<int> work =
        convert(converter.from_bytes(getValidCipherText(cipher_text)));

    for (unsigned i = 0; i < work.size(); i++) {
        work[i] = (work[i] + alphaNum.size()
                   - key[i % key.size()])
                  % alphaNum.size();
    }

    return converter.to_bytes(convert(work));
}

// Проверка ключа
std::string modAlphaCipher::getValidKey(const std::string& s)
{
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;

    if (s.empty()) {
        throw cipher_error("Ключ не должен быть пустым");
    }

    std::wstring tmp = converter.from_bytes(s);

    for (auto& c : tmp) {

        if (c >= L'а' && c <= L'я') {
            c = c - L'а' + L'А';
        }
        else if (c == L'ё') {
            c = L'Ё';
        }

        if (alphaNum.find(c) == alphaNum.end()) {
            throw cipher_error("Недопустимый ключ: " + s);
        }
    }

    // Проверка вырожденного ключа
    bool degenerate = true;

    for (unsigned i = 1; i < tmp.size(); i++) {
        if (tmp[i] != tmp[0]) {
            degenerate = false;
            break;
        }
    }

    if (degenerate && tmp.size() > 1) {
        throw cipher_error("Вырожденный ключ");
    }
    return converter.to_bytes(tmp);
}

// Проверка открытого текста
std::string modAlphaCipher::getValidOpenText(const std::string& s)
{
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;

    std::wstring tmp = converter.from_bytes(s);
    std::wstring result;

    for (auto c : tmp) {

        if (c >= L'а' && c <= L'я') {
            c = c - L'а' + L'А';
        }
        else if (c == L'ё') {
            c = L'Ё';
        }

        if (alphaNum.find(c) != alphaNum.end()) {
            result.push_back(c);
        }
    }

    if (result.empty()) {
        throw cipher_error(
            "Открытый текст пуст или не содержит русских букв"
        );
    }

    return converter.to_bytes(result);
}

// Проверка зашифрованного текста
std::string modAlphaCipher::getValidCipherText(const std::string& s)
{
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;

    if (s.empty()) {
        throw cipher_error(
            "Зашифрованный текст не должен быть пустым"
        );
    }

    std::wstring tmp = converter.from_bytes(s);

    for (auto c : tmp) {
        if (alphaNum.find(c) == alphaNum.end()) {
            throw cipher_error(
                "Недопустимый зашифрованный текст: " + s
            );
        }
    }

    return s;
}

// Преобразование строки в числовой вектор
std::vector<int> modAlphaCipher::convert(const std::wstring& s)
{
    std::vector<int> result;

    for (auto c : s) {
        auto it = alphaNum.find(c);

        if (it == alphaNum.end()) {
            throw cipher_error("Обнаружен недопустимый символ");
        }

        result.push_back(it->second);
    }

    return result;
}

// Преобразование числового вектора в строку
std::wstring modAlphaCipher::convert(const std::vector<int>& v)
{
    std::wstring result;

    for (auto i : v) {
        result.push_back(numAlpha[i]);
    }

    return result;
}
