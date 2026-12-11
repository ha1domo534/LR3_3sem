#pragma once

#include "ds/container.h"
#include "ds/doubly_list.h"

#include <cstddef>
#include <string>
#include <vector>

namespace ds {

// Очередь на основе двусвязного списка: добавление в хвост и извлечение
// из головы за O(1).
class Queue final : public Container {
public:
    void push(const std::string& value);
    std::string pop();
    [[nodiscard]] const std::string& front() const;
    [[nodiscard]] const std::string& back() const;

    [[nodiscard]] std::size_t size() const override;
    void clear() override;
    // От головы к хвосту.
    [[nodiscard]] std::vector<std::string> toVector() const override;
    [[nodiscard]] std::string typeName() const override;

protected:
    void fromVector(const std::vector<std::string>& items) override;

private:
    DoublyList items_;
};

}  // namespace ds
