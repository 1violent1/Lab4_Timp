/**
 * @file main.cpp
 * @brief Главная программа для табличного шифра.
 */
#include "TableCipher.h"
#include <iostream>
#include <string>
#include <clocale>

/**
 * @brief Точка входа в программу табличного шифра.
 */
int main()
{
    std::setlocale(LC_ALL, "");

    try {
        int key;
        int choice;
        std::wstring text;

        std::wcout << L"Табличный шифр\n";
        std::wcout << L"1 - Зашифровать текст\n";
        std::wcout << L"2 - Расшифровать текст\n";
        std::wcout << L"Выберите действие: ";
        std::wcin >> choice;

        std::wcout << L"Введите числовой ключ: ";
        std::wcin >> key;
        std::wcin.ignore();

        std::wcout << L"Введите текст: ";
        std::getline(std::wcin, text);

        TableCipher cipher(key);

        if (choice == 1) {
            std::wcout << L"Результат: " << cipher.encrypt(text) << L'\n';
        } else if (choice == 2) {
            std::wcout << L"Результат: " << cipher.decrypt(text) << L'\n';
        } else {
            std::wcerr << L"Ошибка: неизвестное действие.\n";
            return 1;
        }
    } catch (const cipher_error& e) {
        std::cerr << "Ошибка: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
