/** @file
 * @author Попков В.С.
 * @version 1.0
 * @date 11.12.2026
 * @copyright ИБСТ ПГУ
 * @warning Это учебный пример
 * @brief Реализация модуля шифрования табличной маршрутной перестановкой
 */
#include "TableCipher.h"
#include <string>
#include <vector>

TableCipher::TableCipher(int key)
    : key(getValidKey(key))
{
}

std::wstring TableCipher::encrypt(const std::wstring& text)
{
    std::wstring valid_text = getValidOpenText(text);
    int rows = (static_cast<int>(valid_text.length()) + key - 1) / key;
    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(key, L' '));
    size_t index = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < key; j++) {
            if (index < valid_text.length()) {
                table[i][j] = valid_text[index];
                index++;
            }
        }
    }
    std::wstring encrypted_text;
    for (int i = key - 1; i >= 0; i--) {
        for (int j = 0; j < rows; j++) {
            encrypted_text += table[j][i];
        }
    }
    return encrypted_text;
}

std::wstring TableCipher::decrypt(const std::wstring& encrypted_text)
{
    std::wstring valid_text = getValidCipherText(encrypted_text);
    int rows = static_cast<int>(valid_text.length()) / key;
    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(key, L' '));
    size_t index = 0;
    for (int i = key - 1; i >= 0; i--) {
        for (int j = 0; j < rows; ++j) {
            if (index < valid_text.length()) {
                table[j][i] = valid_text[index];
                index++;
            }
        }
    }
    std::wstring decrypted_text;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < key; j++) {
            decrypted_text += table[i][j];
        }
    }
    return decrypted_text;
}

inline int TableCipher::getValidKey(int key)
{
    if (key <= 0)
        throw cipher_error("Invalid key: key must be greater than 0");
    if (key == 1)
        throw cipher_error("Weak key: key must be greater than 1");
    return key;
}

inline std::wstring TableCipher::getValidOpenText(const std::wstring& s)
{
    if (s.empty())
        throw cipher_error("Empty open text");
    bool all_spaces = true;
    for (auto c : s) {
        if (c != L' ' && c != L'\t') {
            all_spaces = false;
            break;
        }
    }
    if (all_spaces)
        throw cipher_error("Empty open text");
    if (key > static_cast<int>(s.length()))
        throw cipher_error("Invalid key: key is greater than text length");
    return s;
}

inline std::wstring TableCipher::getValidCipherText(const std::wstring& s)
{
    if (s.empty())
        throw cipher_error("Empty cipher text");
    if (s.length() % key != 0)
        throw cipher_error("Invalid cipher text: length must be a multiple of key");
    return s;
}
