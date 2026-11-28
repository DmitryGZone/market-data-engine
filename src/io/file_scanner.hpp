#pragma once

#include <expected>
#include <filesystem>
#include <span>
#include <string>
#include <vector>

#include "common/error.hpp"

namespace mde::io {

// Ищет CSV-файлы непосредственно в каталоге dir (без обхода подкаталогов).
// Файл подходит, если его имя содержит хотя бы одну из масок как подстроку;
// пустой список масок означает «все CSV-файлы» (specs.md, раздел 2.2).
//
// Ошибка — только когда каталог нельзя прочитать. «Ничего не нашлось» — это пустой вектор,
// а не ошибка: решение, что с этим делать, принимает вызывающий код.
//
// TODO(MDE-4): реализация и тесты.
[[nodiscard]] std::expected<std::vector<std::filesystem::path>, Error>
find_csv_files(const std::filesystem::path& dir, std::span<const std::string> masks);

}  // namespace mde::io
