#pragma once

#include "ds/container.h"
#include "ds/singly_list.h"

#include <cstddef>
#include <string>
#include <vector>

namespace ds {

// Стек на основе односвязного списка (композиция): вершина — голова списка,
// push и pop выполняются за O(1).
class Stack final : public Container {
public:
    void push(const std::string& value);
    std::string pop();
    [[nodiscard]] const std::string& top() const;

    [[nodiscard]] std::size_t size() const override;
    void clear() override;
    // От вершины ко дну.
    [[nodiscard]] std::vector<std::string> toVector() const override;
    [[nodiscard]] std::string typeName() const override;

protected:
    void fromVector(const std::vector<std::string>& items) override;

private:
    SinglyList items_;
};

}  // namespace ds
