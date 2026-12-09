#include <UnitTest++/UnitTest++.h>
#include "routeCipher.h"

// Проверка создания объекта с правильным ключом
TEST(ValidKey)
{
    routeCipher cipher(3);
}

// Проверка нулевого ключа
TEST(InvalidKeyZero)
{
    CHECK_THROW(routeCipher(0), cipher_error);
}

// Проверка отрицательного ключа
TEST(InvalidKeyNegative)
{
    CHECK_THROW(routeCipher(-1), cipher_error);
}

// Проверка шифрования открытого текста
TEST(Encrypt)
{
    routeCipher cipher(3);
    CHECK_EQUAL("ИТРЕПВ", cipher.encrypt("ПРИВЕТ"));
}

// Проверка расшифрования текста
TEST(Decrypt)
{
    routeCipher cipher(3);
    CHECK_EQUAL("ПРИВЕТ", cipher.decrypt("ИТРЕПВ"));
}

// Проверка пустого открытого текста
TEST(EmptyOpenText)
{
    routeCipher cipher(3);
    CHECK_THROW(cipher.encrypt(""), cipher_error);
}

// Проверка недопустимых символов открытого текста
TEST(InvalidOpenText)
{
    routeCipher cipher(3);
    CHECK_THROW(cipher.encrypt("ABC"), cipher_error);
}

// Проверка пустого зашифрованного текста
TEST(EmptyCipherText)
{
    routeCipher cipher(3);
    CHECK_THROW(cipher.decrypt(""), cipher_error);
}

// Проверка шифрования и расшифрования текста с пробелами
TEST(RoundTrip)
{
    routeCipher cipher(3);
    std::string text = "ПРИВЕТ МИР";

    CHECK_EQUAL(text, cipher.decrypt(cipher.encrypt(text)));
}

int main()
{
    return UnitTest::RunAllTests();
}
