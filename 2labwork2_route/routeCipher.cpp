#include <locale>
#include <codecvt>
#include <vector>
#include <string>
#include <stdexcept>
#include "routeCipher.h"

// Проверка ключа
int routeCipher::getValidKey(int k)
{
    if (k <= 0) {
        throw cipher_error(
            "Недопустимый ключ: ключ должен быть положительным числом"
        );
    }

    return k;
}

// Проверка открытого текста
std::string routeCipher::getValidOpenText(const std::string& text)
{
    if (text.empty()) {
        throw cipher_error(
            "Открытый текст не должен быть пустым"
        );
    }

    try {
        std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
        std::wstring wideText = converter.from_bytes(text);

        for (auto c : wideText) {

            if (!((c >= L'А' && c <= L'Я') ||
                  (c >= L'а' && c <= L'я') ||
                  c == L'Ё' || c == L'ё' ||
                  c == L' ')) {

                throw cipher_error(
                    "Недопустимый символ в открытом тексте"
                );
            }
        }
    }
    catch (const cipher_error&) {
        throw;
    }
    catch (const std::exception&) {
        throw cipher_error(
            "Некорректная кодировка открытого текста"
        );
    }

    return text;
}

// Проверка зашифрованного текста
std::string routeCipher::getValidCipherText(const std::string& text)
{
    if (text.empty()) {
        throw cipher_error(
            "Зашифрованный текст не должен быть пустым"
        );
    }

    try {
        std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
        converter.from_bytes(text);
    }
    catch (const std::exception&) {
        throw cipher_error(
            "Некорректная кодировка зашифрованного текста"
        );
    }

    return text;
}

// Конструктор
routeCipher::routeCipher(int k)
    : key(getValidKey(k))
{
}

// Шифрование
std::string routeCipher::encrypt(const std::string& text)
{
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;

    std::wstring wideText =
        converter.from_bytes(getValidOpenText(text));

    int rows = static_cast<int>(
        (wideText.size() + key - 1) / key
    );

    std::vector<std::vector<wchar_t>> table(
        rows, std::vector<wchar_t>(key)
    );

    std::vector<std::vector<bool>> filled(
        rows, std::vector<bool>(key, false)
    );

    int index = 0;

    // Заполняем таблицу слева направо, сверху вниз
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < key; j++) {

            if (index < static_cast<int>(wideText.size())) {
                table[i][j] = wideText[index];
                filled[i][j] = true;
                index++;
            }
        }
    }

    std::wstring result;

    // Считываем столбцы справа налево
    for (int j = key - 1; j >= 0; j--) {
        for (int i = 0; i < rows; i++) {

            if (filled[i][j]) {
                result += table[i][j];
            }
        }
    }

    return converter.to_bytes(result);
}

// Расшифрование
std::string routeCipher::decrypt(const std::string& text)
{
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;

    std::wstring wideText =
        converter.from_bytes(getValidCipherText(text));

    int rows = static_cast<int>(
        (wideText.size() + key - 1) / key
    );

    int remainder = static_cast<int>(
        wideText.size() % key
    );

    std::vector<std::vector<wchar_t>> table(
        rows, std::vector<wchar_t>(key)
    );

    std::vector<std::vector<bool>> filled(
        rows, std::vector<bool>(key, false)
    );

    int index = 0;

    // Заполняем таблицу в порядке считывания шифротекста
    for (int j = key - 1; j >= 0; j--) {
        for (int i = 0; i < rows; i++) {

            // Пропускаем незаполненные ячейки последней строки
            if (i == rows - 1 &&
                remainder != 0 &&
                j >= remainder) {
                continue;
            }

            if (index < static_cast<int>(wideText.size())) {
                table[i][j] = wideText[index];
                filled[i][j] = true;
                index++;
            }
        }
    }

    std::wstring result;

    // Считываем таблицу слева направо, сверху вниз
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < key; j++) {

            if (filled[i][j]) {
                result += table[i][j];
            }
        }
    }

    return converter.to_bytes(result);
}
