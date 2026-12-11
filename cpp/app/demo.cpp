// Демонстрация классов ЛР3: работа через общий интерфейс Container
// и двоичная сериализация в файл и обратно.
//
//   ./demo [каталог для файлов]   (по умолчанию — текущий каталог)

#include "ds/array.h"
#include "ds/complete_binary_tree.h"
#include "ds/doubly_list.h"
#include "ds/hash_table.h"
#include "ds/queue.h"
#include "ds/singly_list.h"
#include "ds/stack.h"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace {

std::string join(const std::vector<std::string>& items) {
    std::string out;
    for (std::size_t i = 0; i < items.size(); i++) out += (i ? ", " : "") + items[i];
    return "[" + out + "]";
}

int run(int argc, char* argv[]);

}  // namespace

int main(int argc, char* argv[]) {
    try {
        return run(argc, argv);
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }
}

namespace {

int run(int argc, char* argv[]) {
    const std::string dir = argc > 1 ? std::string(argv[1]) + "/" : "";

    auto array = std::make_unique<ds::Array>();
    auto slist = std::make_unique<ds::SinglyList>();
    auto dlist = std::make_unique<ds::DoublyList>();
    auto stack = std::make_unique<ds::Stack>();
    auto queue = std::make_unique<ds::Queue>();
    auto table = std::make_unique<ds::HashTable>();
    auto tree = std::make_unique<ds::CompleteBinaryTree>();
    for (const char* s : {"alpha", "beta", "gamma", "delta"}) {
        array->pushBack(s);
        slist->pushBack(s);
        dlist->pushFront(s);
        stack->push(s);
        queue->push(s);
        table->put(s, std::to_string(std::string(s).size()));
        tree->insert(s);
    }

    // Полиморфизм: все структуры обрабатываются через указатель на интерфейс.
    std::vector<std::unique_ptr<ds::Container>> containers;
    containers.push_back(std::move(array));
    containers.push_back(std::move(slist));
    containers.push_back(std::move(dlist));
    containers.push_back(std::move(stack));
    containers.push_back(std::move(queue));
    containers.push_back(std::move(table));
    containers.push_back(std::move(tree));

    for (const auto& c : containers) {
        const std::string path = dir + c->typeName() + ".bin";
        const auto before = c->toVector();
        c->saveToFile(path);
        c->clear();
        c->loadFromFile(path);
        std::cout << c->typeName() << ": " << join(before) << " -> " << path << " -> " << join(c->toVector())
                  << (before == c->toVector() ? "  OK" : "  MISMATCH") << "\n";
    }
    return 0;
}

}  // namespace
