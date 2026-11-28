#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace mde::util {

// Убирает пробельные символы по краям. Возвращает view на исходную строку — без копирования.
[[nodiscard]] std::string_view trim(std::string_view s) noexcept;

// Делит строку по разделителю. Пустые поля сохраняются: "a;;b" -> {"a", "", "b"}, "a;" -> {"a", ""}.
[[nodiscard]] std::vector<std::string> split(std::string_view s, char delimiter);

}  // namespace mde::util
