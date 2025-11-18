#pragma once
#include <string_view>
#include <string>
#include <type_traits>
#include <vector>
#include <fcntl.h>
#include <unistd.h>
#include <charconv>
#include <algorithm>

// проверяет, что строка `string` начинается с `text`.
bool StartsWith(std::string_view string, std::string_view text);

// проверяет, что строка `string` оканчивается на `text`.
bool EndsWith(std::string_view string, std::string_view text);

// возвращает `string` с убранным `prefix`, если `string` не начинается на `prefix`, возвращает
// `string`.
std::string_view StripPrefix(std::string_view string, std::string_view prefix);

// тоже самое, но с суффиксом.
std::string_view StripSuffix(std::string_view string, std::string_view suffix);

// тоже самое, что и `s.substr(pos, n)`, но если `n` больше `s.size()`, то возвращается `s`.
std::string_view ClippedSubstr(std::string_view s, size_t pos, size_t n = std::string_view::npos);

// `strip` строки, удаляем все символы с обоих концов вида
// [isspace](https://en.cppreference.com/w/cpp/string/byte/isspace).
std::string_view StripAsciiWhitespace(std::string_view s);

// делаем `split` строки по `delim`. Подумайте, прежде чем копипастить из уже имеющейся задачи.
// Обойдитесь одной аллокацией памяти.
std::vector<std::string_view> StrSplit(std::string_view text, std::string_view delim);

// открывает файл и читает `n` байт из filename. Используйте Linux Syscalls `open`, `read`, `close`.
// Если открыть или прочитать файл нельзя, возвращает пустую строчку.
std::string ReadN(const std::string& filename, size_t n);

// добавляет к `path` файловой системы символ `/`, если его не было.
std::string AddSlash(std::string_view path);

// убирает `/` из `path`, если это не сам путь `/` и путь заканчивается на `/`.
std::string_view RemoveSlash(std::string_view path);

// известно, что `path` — корректный путь до файла без слеша на конце, верните папку, в которой этот
// файл лежит без слеша на конце, если это не корень.
std::string_view Dirname(std::string_view path);

// известно, что `path` — корректный путь до файла, верните его название.
std::string_view Basename(std::string_view path);

// известно, что `path` — корректный путь, но `/` могут повторяться, надо убрать все повторения.
std::string CollapseSlashes(std::string_view path);

// склеить все строки в одну через `delimiter`. Обойдитесь одной аллокацией памяти.
std::string StrJoin(const std::vector<std::string_view>& strings, std::string_view delimiter);

// склеить все аргументы в один в их строковом представлении. Должны поддерживаться числа (`int,
// long, long long` и их `unsigned` версии), также все строковые типы (`std::string,
// std::string_view, const char*`). Аргументов в `StrCat` не больше пяти. Придумайте как это сделать
// за одну аллокацию памяти.
template <typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
inline size_t GetSize(T value) {
    char buffer[20];
    auto [ptr, ec] = std::to_chars(buffer, buffer + sizeof(buffer), value);
    return ptr - buffer;
}

inline size_t GetSize(std::string_view sv) {
    return sv.size();
}

template <typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
inline void AppendToString(std::string& result, T value) {
    char buffer[20];
    auto [ptr, ec] = std::to_chars(buffer, buffer + sizeof(buffer), value);
    result.append(buffer, ptr - buffer);
}

inline void AppendToString(std::string& result, std::string_view sv) {
    result.append(sv);
}

template <typename... Args>
std::string StrCat(Args&&... args) {
    size_t total_size = (0 + ... + GetSize(std::forward<Args>(args)));

    std::string result;
    result.reserve(total_size);
    (AppendToString(result, std::forward<Args>(args)), ...);

    return result;
}
