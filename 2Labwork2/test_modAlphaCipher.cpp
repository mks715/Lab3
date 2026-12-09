#include <UnitTest++/UnitTest++.h>
#include "modAlphaCipher.h"

// Проверка создания объекта с правильным ключом
TEST(ValidKey)
{
    modAlphaCipher cipher("АБВ");
}

// Проверка шифрования
TEST(Encrypt)
{
    modAlphaCipher cipher("АБВ");
    CHECK_EQUAL("ПСКВЁФ", cipher.encrypt("ПРИВЕТ"));
}

// Проверка расшифрования
TEST(Decrypt)
{
    modAlphaCipher cipher("АБВ");
    CHECK_EQUAL("ПРИВЕТ", cipher.decrypt("ПСКВЁФ"));
}

// Проверка пустого ключа
TEST(EmptyKey)
{
    CHECK_THROW(modAlphaCipher(""), cipher_error);
}

// Проверка недопустимого ключа
TEST(InvalidKey)
{
    CHECK_THROW(modAlphaCipher("ABC"), cipher_error);
}

// Проверка вырожденного ключа
TEST(DegenerateKey)
{
    CHECK_THROW(modAlphaCipher("ААА"), cipher_error);
}

// Проверка пустого открытого текста
TEST(EmptyOpenText)
{
    modAlphaCipher cipher("АБВ");
    CHECK_THROW(cipher.encrypt(""), cipher_error);
}

// Проверка пустого зашифрованного текста
TEST(EmptyCipherText)
{
    modAlphaCipher cipher("АБВ");
    CHECK_THROW(cipher.decrypt(""), cipher_error);
}

// Проверка недопустимого зашифрованного текста
TEST(InvalidCipherText)
{
    modAlphaCipher cipher("АБВ");
    CHECK_THROW(cipher.decrypt("ABC"), cipher_error);
}

int main()
{
    return UnitTest::RunAllTests();
}
