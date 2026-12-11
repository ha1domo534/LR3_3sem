#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>

namespace ds {

// Интерфейс всех структур данных. Определяет общие операции и двоичную
// сериализацию: формат одинаков для всех классов, различается только
// имя типа в заголовке.
//
// Формат файла (little-endian):
//   4 байта  — сигнатура "DSB1"
//   1 байт   — длина имени типа, затем само имя
//   8 байт   — число элементов N
//   N раз    — 8 байт длины строки и её байты
class Container {
public:
    Container() = default;
    Container(const Container&) = default;
    Container(Container&&) noexcept = default;
    Container& operator=(const Container&) = default;
    Container& operator=(Container&&) noexcept = default;
    virtual ~Container() = default;

    [[nodiscard]] virtual std::size_t size() const = 0;
    [[nodiscard]] bool empty() const { return size() == 0; }
    virtual void clear() = 0;

    // Содержимое в порядке, достаточном для восстановления структуры.
    [[nodiscard]] virtual std::vector<std::string> toVector() const = 0;
    [[nodiscard]] virtual std::string typeName() const = 0;

    void save(std::ostream& out) const;
    void load(std::istream& in);   // заменяет текущее содержимое

    void saveToFile(const std::string& path) const;
    void loadFromFile(const std::string& path);

protected:
    // Восстановление из toVector(). Вызывается после clear().
    virtual void fromVector(const std::vector<std::string>& items) = 0;
};

}  // namespace ds
