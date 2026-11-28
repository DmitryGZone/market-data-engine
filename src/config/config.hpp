#pragma once

#include <expected>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include "common/error.hpp"

namespace mde::config {

// Настройки приложения из секции [main] TOML-файла (см. specs.md, раздел 2.2).
struct Config {
    std::filesystem::path input_dir;
    // Пусто, если параметр не задан: значение по умолчанию выбирает вызывающий код,
    // чтобы правило «куда писать по умолчанию» жило в одном месте.
    std::optional<std::filesystem::path> output_dir;
    std::vector<std::string> filename_masks;
};

// Читает и валидирует конфигурацию. Не бросает исключений: любая проблема
// (нет файла, битый TOML, нет обязательного параметра, неверный тип) — это Error.
//
// TODO(MDE-3): реализация. Разбор аргументов командной строки — тоже MDE-3,
// его интерфейс автор задачи предлагает сам и согласует с Максом.
[[nodiscard]] std::expected<Config, Error> load_config(const std::filesystem::path& path);

}  // namespace mde::config
