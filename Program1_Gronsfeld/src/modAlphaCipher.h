/** @file
 * @author Попков В.С.
 * @version 1.0
 * @date 11.12.2026
 * @copyright ИБСТ ПГУ
 * @warning Это учебный пример
 * @brief Заголовочный файл для модуля шифрования методом Гронсфельда
 */
#pragma once
#include <map>
#include <string>
#include <vector>
#include <stdexcept>

#ifndef CIPHER_ERROR_DEFINED
#define CIPHER_ERROR_DEFINED
/** @brief Класс-исключение модулей шифрования
 * @details Производный от std::invalid_argument. Позволяет отличать
 * исключения, возбуждённые модулями шифрования, от исключений стандартной библиотеки.
 */
class cipher_error: public std::invalid_argument {
public:
    /** @brief Конструктор с сообщением в виде std::string
     * @param [in] what_arg Текст сообщения об ошибке
     */
    explicit cipher_error (const std::string& what_arg):
        std::invalid_argument(what_arg) {}
    /** @brief Конструктор с сообщением в виде строки Си
     * @param [in] what_arg Текст сообщения об ошибке
     */
    explicit cipher_error (const char* what_arg):
        std::invalid_argument(what_arg) {}
};
#endif

/** @brief Шифрование методом Гронсфельда
 * @details Ключ устанавливается в конструкторе.
 * Для зашифровывания и расшифровывания предназначены методы encrypt и decrypt.
 * Алфавит сообщения: прописные буквы русского алфавита (33 буквы, включая Ё).
 * @warning Реализация только для русского языка
 */
class modAlphaCipher
{
private:
    std::wstring numAlpha = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< алфавит по порядку
    std::map<wchar_t, int> alphaNum; ///< ассоциативный массив "номер по символу"
    std::vector<int> key;            ///< ключ в числовом виде

    /** @brief Преобразование "строка-вектор"
     * @param [in] s Строка из символов алфавита
     * @return Вектор номеров символов в алфавите
     */
    std::vector<int> convert(const std::wstring& s);

    /** @brief Преобразование "вектор-строка"
     * @param [in] v Вектор номеров символов в алфавите
     * @return Строка из символов алфавита
     */
    std::wstring convert(const std::vector<int>& v);

    /** @brief Валидация ключа
     * @param [in] s Ключ
     * @return Ключ, в котором строчные буквы заменены прописными
     * @throw cipher_error, если ключ пустой или содержит не-буквы русского алфавита
     */
    std::wstring getValidKey(const std::wstring & s);

    /** @brief Валидация открытого текста
     * @param [in] s Открытый текст
     * @return Текст из прописных букв; строчные буквы преобразованы,
     * все остальные символы удалены
     * @throw cipher_error, если после удаления не-букв текст пустой
     */
    std::wstring getValidOpenText(const std::wstring & s);

    /** @brief Валидация зашифрованного текста
     * @param [in] s Зашифрованный текст
     * @return Тот же текст без изменений
     * @throw cipher_error, если текст пустой или содержит символы,
     * отличные от прописных букв русского алфавита
     */
    std::wstring getValidCipherText(const std::wstring & s);
public:
    modAlphaCipher() = delete; ///< конструктор без параметров запрещён

    /** @brief Конструктор для установки ключа
     * @param [in] skey Ключ шифрования. Строчные буквы преобразуются в прописные.
     * @throw cipher_error, если ключ пустой, содержит не-буквы русского алфавита
     * или является вырожденным (больше половины символов ключа равны «А»)
     */
    modAlphaCipher(const std::wstring& skey);

    /** @brief Зашифровывание
     * @param [in] open_text Открытый текст. Не должен быть пустой строкой.
     * Строчные буквы автоматически преобразуются в прописные.
     * Все не-буквы удаляются.
     * @return Зашифрованная строка
     * @throw cipher_error, если после удаления не-букв текст пустой
     */
    std::wstring encrypt(const std::wstring& open_text);

    /** @brief Расшифровывание
     * @param [in] cipher_text Зашифрованный текст. Не должен быть пустой строкой
     * и должен состоять только из прописных букв русского алфавита.
     * @return Расшифрованная строка
     * @throw cipher_error, если текст пустой или содержит недопустимые символы
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};
