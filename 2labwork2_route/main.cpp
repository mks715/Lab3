#include <iostream>
#include <string>
#include <limits>
#include "routeCipher.h"

int main()
{
    int choice;

    while (true)
    {
        std::cout << "\n1. Зашифровать текст" << std::endl;
        std::cout << "2. Расшифровать текст" << std::endl;
        std::cout << "0. Выход" << std::endl;
        std::cout << "Выберите действие: ";

        if (!(std::cin >> choice))
        {
            std::cerr << "Ошибка: необходимо ввести номер действия."
                      << std::endl;

            if (std::cin.eof())
                return 1;

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        if (choice == 0)
        {
            std::cout << "Выход из программы." << std::endl;
            break;
        }

        if (choice != 1 && choice != 2)
        {
            std::cerr << "Ошибка: неизвестное действие."
                      << std::endl;

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        try
        {
            std::string text;
            int key;

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            if (choice == 1)
                std::cout << "Введите текст: ";
            else
                std::cout << "Введите зашифрованный текст: ";

            std::getline(std::cin, text);

            if (!std::cin)
                throw cipher_error("Не удалось прочитать текст");

            if (text.empty())
            {
                if (choice == 1)
                    throw cipher_error(
                        "Открытый текст не должен быть пустым"
                    );
                else
                    throw cipher_error(
                        "Зашифрованный текст не должен быть пустым"
                    );
            }

            std::cout << "Введите ключ: ";

            if (!(std::cin >> key))
            {
                if (std::cin.eof())
                    throw cipher_error("Не удалось прочитать ключ");

                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n'
                );

                throw cipher_error(
                    "Ключ должен быть целым числом"
                );
            }

            routeCipher cipher(key);

            if (choice == 1)
            {
                std::string encrypted = cipher.encrypt(text);

                std::cout << "Зашифрованный текст: "
                          << encrypted << std::endl;
            }
            else
            {
                std::string decrypted = cipher.decrypt(text);

                std::cout << "Расшифрованный текст: "
                          << decrypted << std::endl;
            }

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
        }
        catch (const cipher_error& e)
        {
            std::cerr << "Ошибка: " << e.what() << std::endl;
        }
        catch (const std::exception& e)
        {
            std::cerr << "Не удалось выполнить операцию: "
                      << e.what() << std::endl;
        }
    }

    return 0;
}
