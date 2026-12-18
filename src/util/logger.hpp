#pragma once

#include <expected>
#include <memory>
#include <string>
#include <string_view>

#include <spdlog/common.h>
#include <spdlog/logger.h>
#include <toml++/toml.hpp>

#include "common/error.hpp"

namespace mde::util {

// Формат строки лога из specs.md, раздел 5.3.
inline constexpr std::string_view kDefaultLogPattern = "[%Y-%m-%d %H:%M:%S.%e] [%l] %v";

// Настройки логирования из секции [logging]. Значения по умолчанию действуют,
// если секции или отдельного параметра в конфиге нет.
struct LoggingSettings {
    spdlog::level::level_enum level = spdlog::level::info;
    std::string pattern{kDefaultLogPattern};
};

// Читает секцию [logging] из уже разобранного TOML-документа:
//   [logging]
//   level   = 'debug'                     # trace, debug, info, warn, error, critical, off
//   pattern = '[%H:%M:%S.%e] [%l] %v'     # синтаксис шаблонов spdlog
// Принимает таблицу, а не путь, чтобы файл конфигурации разбирался один раз — в load_config.
// Ошибка — если [logging] или её параметры заданы не тем типом.
[[nodiscard]] std::expected<LoggingSettings, Error> parse_logging_settings(const toml::table& root);

// Собирает логгер с двумя приёмниками: сообщения уровня error и выше уходят в err_sink,
// всё остальное — в out_sink. Приёмники передаются снаружи, чтобы тесты могли писать в память.
[[nodiscard]] std::shared_ptr<spdlog::logger> make_logger(const LoggingSettings& settings,
                                                          spdlog::sink_ptr out_sink,
                                                          spdlog::sink_ptr err_sink);

// Делает логгером по умолчанию логгер, пишущий в stdout/stderr.
// После вызова свободные функции spdlog::info(...) и т.п. идут через него.
void init_logger(const LoggingSettings& settings);

}  // namespace mde::util
