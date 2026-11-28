#pragma once

#include <string>

namespace mde {

// Единый тип ошибки для std::expected во всех модулях.
// Сообщение должно быть понятно пользователю без чтения кода: что случилось и с чем (путь, параметр).
struct Error {
    std::string message;
};

}  // namespace mde
