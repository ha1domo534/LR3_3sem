#include "ds/container.h"

#include <array>
#include <cstdint>
#include <fstream>
#include <istream>
#include <limits>
#include <ostream>
#include <stdexcept>

namespace ds {

namespace {

constexpr std::array<char, 4> kMagic = {'D', 'S', 'B', '1'};
// Ограничения защищают от испорченного файла с огромными длинами.
constexpr std::uint64_t kMaxItems = 100'000'000;
constexpr std::uint64_t kMaxItemLength = 64ULL * 1024 * 1024;

void writeU64(std::ostream& out, std::uint64_t v) {
    std::array<char, 8> bytes{};
    for (std::size_t i = 0; i < bytes.size(); i++) {
        bytes[i] = static_cast<char>((v >> (8 * i)) & 0xFFU);
    }
    out.write(bytes.data(), bytes.size());
}

std::uint64_t readU64(std::istream& in) {
    std::array<char, 8> bytes{};
    if (!in.read(bytes.data(), bytes.size())) throw std::runtime_error("unexpected end of data");
    std::uint64_t v = 0;
    for (std::size_t i = 0; i < bytes.size(); i++) {
        v |= static_cast<std::uint64_t>(static_cast<unsigned char>(bytes[i])) << (8 * i);
    }
    return v;
}

}  // namespace

void Container::save(std::ostream& out) const {
    const std::string type = typeName();
    out.write(kMagic.data(), kMagic.size());
    out.put(static_cast<char>(type.size()));
    out.write(type.data(), static_cast<std::streamsize>(type.size()));
    const std::vector<std::string> items = toVector();
    writeU64(out, items.size());
    for (const std::string& item : items) {
        writeU64(out, item.size());
        out.write(item.data(), static_cast<std::streamsize>(item.size()));
    }
    if (!out) throw std::runtime_error("write failed");
}

void Container::load(std::istream& in) {
    std::array<char, 4> magic{};
    if (!in.read(magic.data(), magic.size()) || magic != kMagic) {
        throw std::runtime_error("bad signature");
    }
    const int typeLength = in.get();
    if (typeLength == std::char_traits<char>::eof()) throw std::runtime_error("unexpected end of data");
    std::string type(static_cast<std::size_t>(typeLength), '\0');
    if (!in.read(type.data(), typeLength)) throw std::runtime_error("unexpected end of data");
    if (type != typeName()) throw std::runtime_error("type mismatch: expected " + typeName() + ", got " + type);

    const std::uint64_t count = readU64(in);
    if (count > kMaxItems) throw std::runtime_error("too many items");
    std::vector<std::string> items;
    items.reserve(static_cast<std::size_t>(count));
    for (std::uint64_t i = 0; i < count; i++) {
        const std::uint64_t length = readU64(in);
        if (length > kMaxItemLength) throw std::runtime_error("item too long");
        std::string item(static_cast<std::size_t>(length), '\0');
        if (!in.read(item.data(), static_cast<std::streamsize>(length))) {
            throw std::runtime_error("unexpected end of data");
        }
        items.push_back(std::move(item));
    }
    // Содержимое меняется только после успешного чтения всего файла.
    clear();
    fromVector(items);
}

void Container::saveToFile(const std::string& path) const {
    std::ofstream out(path, std::ios::binary);
    if (!out) throw std::runtime_error("cannot open " + path);
    save(out);
}

void Container::loadFromFile(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("cannot open " + path);
    load(in);
}

}  // namespace ds
