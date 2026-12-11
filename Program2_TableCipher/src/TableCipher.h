/** @file
 * @author Попков В.С.
 * @version 1.0
 * @date 11.12.2026
 * @copyright ИБСТ ПГУ
 * @warning Это учебный пример
 * @brief Заголовочный файл для модуля шифрования табличной маршрутной перестановкой
 */
#pragma once
#include <string>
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

/** @brief Шифрование табличной маршрутной перестановкой
 * @details Ключ — количество столбцов таблицы, устанавливается в конструкторе.
 * Маршрут записи: по горизонтали слева направо, сверху вниз.
 * Маршрут считывания: сверху вниз, справа налево.
 * Если длина текста не кратна ключу, пустые ячейки таблицы заполняются пробелами.
 * Для зашифровывания и расшифровывания предназначены методы encrypt и decrypt.
 * @warning Реализация только для строк типа std::wstring
 */
class TableCipher
{
private:
    int key; ///< ключ — количество столбцов таблицы

    /** @brief Валидация ключа
     * @param [in] key Количество столбцов таблицы
     * @return Тот же ключ без изменений
     * @throw cipher_error, если ключ меньше или равен нулю либо равен единице
     */
    int getValidKey(int key);

    /** @brief Валидация открытого текста
     * @param [in] s Открытый текст
     * @return Тот же текст без изменений
     * @throw cipher_error, если текст пустой, состоит только из пробелов
     * и табуляций или ключ больше длины текста
     */
    std::wstring getValidOpenText(const std::wstring& s);

    /** @brief Валидация зашифрованного текста
     * @param [in] s Зашифрованный текст
     * @return Тот же текст без изменений
     * @throw cipher_error, если текст пустой или его длина не кратна ключу
     */
    std::wstring getValidCipherText(const std::wstring& s);
public:
    TableCipher() = delete; ///< конструктор без параметров запрещён

    /** @brief Конструктор для установки ключа
     * @param [in] key Количество столбцов таблицы. Должно быть больше единицы.
     * @throw cipher_error, если ключ меньше или равен единице
     */
    TableCipher(int key);

    /** @brief Зашифровывание
     * @param [in] text Открытый текст. Не должен быть пустым и не должен
     * состоять только из пробелов; его длина не меньше ключа.
     * @return Зашифрованная строка
     * @throw cipher_error, если текст не прошёл проверку
     */
    std::wstring encrypt(const std::wstring& text);

    /** @brief Расшифровывание
     * @param [in] encrypted_text Зашифрованный текст. Не должен быть пустым,
     * его длина должна быть кратна ключу.
     * @return Расшифрованная строка (если при зашифровывании таблица была
     * дополнена, в конце строки остаются пробелы)
     * @throw cipher_error, если текст не прошёл проверку
     */
    std::wstring decrypt(const std::wstring& encrypted_text);
};
