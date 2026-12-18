#include <memory>
#include <sstream>
#include <string>
#include <string_view>

#include <catch2/catch_test_macros.hpp>
#include <spdlog/sinks/ostream_sink.h>
#include <toml++/toml.hpp>

#include "util/logger.hpp"

using mde::util::kDefaultLogPattern;
using mde::util::LoggingSettings;
using mde::util::make_logger;
using mde::util::parse_logging_settings;

namespace {

toml::table parse(std::string_view text) { return toml::parse(text); }

// Логгер, который пишет в две строки в памяти вместо stdout/stderr.
struct CapturedLogger {
    std::ostringstream out;
    std::ostringstream err;
    std::shared_ptr<spdlog::logger> logger;

    explicit CapturedLogger(const LoggingSettings& settings)
        : logger(make_logger(settings, std::make_shared<spdlog::sinks::ostream_sink_st>(out),
                             std::make_shared<spdlog::sinks::ostream_sink_st>(err))) {}
};

}  // namespace

TEST_CASE("без секции [logging] действуют значения по умолчанию", "[logger][config]") {
    const auto settings = parse_logging_settings(parse("[main]\ninput = './in'\n"));

    REQUIRE(settings.has_value());
    CHECK(settings->level == spdlog::level::info);
    CHECK(settings->pattern == kDefaultLogPattern);
}

TEST_CASE("пустая секция [logging] — значения по умолчанию", "[logger][config]") {
    const auto settings = parse_logging_settings(parse("[logging]\n"));

    REQUIRE(settings.has_value());
    CHECK(settings->level == spdlog::level::info);
    CHECK(settings->pattern == kDefaultLogPattern);
}

TEST_CASE("уровень из конфига", "[logger][config]") {
    CHECK(parse_logging_settings(parse("[logging]\nlevel = 'trace'"))->level == spdlog::level::trace);
    CHECK(parse_logging_settings(parse("[logging]\nlevel = 'debug'"))->level == spdlog::level::debug);
    CHECK(parse_logging_settings(parse("[logging]\nlevel = 'warn'"))->level == spdlog::level::warn);
    CHECK(parse_logging_settings(parse("[logging]\nlevel = 'error'"))->level == spdlog::level::err);
    CHECK(parse_logging_settings(parse("[logging]\nlevel = 'critical'"))->level == spdlog::level::critical);
    CHECK(parse_logging_settings(parse("[logging]\nlevel = 'off'"))->level == spdlog::level::off);
}

TEST_CASE("шаблон из конфига, уровень остаётся по умолчанию", "[logger][config]") {
    const auto settings = parse_logging_settings(parse("[logging]\npattern = '%l: %v'"));

    REQUIRE(settings.has_value());
    CHECK(settings->pattern == "%l: %v");
    CHECK(settings->level == spdlog::level::info);
}

TEST_CASE("параметры [logging] неверного типа — ошибка", "[logger][config]") {
    CHECK_FALSE(parse_logging_settings(parse("logging = 'debug'")).has_value());
    CHECK_FALSE(parse_logging_settings(parse("[logging]\nlevel = 1")).has_value());
    CHECK_FALSE(parse_logging_settings(parse("[logging]\npattern = true")).has_value());
}

TEST_CASE("логгер применяет шаблон", "[logger]") {
    CapturedLogger log{LoggingSettings{.level = spdlog::level::info, .pattern = "[%l] %v"}};

    log.logger->info("привет");

    CHECK(log.out.str() == "[info] привет\n");
}

TEST_CASE("логгер отсекает сообщения ниже уровня", "[logger]") {
    CapturedLogger log{LoggingSettings{.level = spdlog::level::warn, .pattern = "%v"}};

    log.logger->debug("debug");
    log.logger->info("info");
    log.logger->warn("warn");

    CHECK(log.out.str() == "warn\n");
}

TEST_CASE("error и critical уходят в stderr, остальное — в stdout", "[logger]") {
    CapturedLogger log{LoggingSettings{.level = spdlog::level::trace, .pattern = "%v"}};

    log.logger->trace("t");
    log.logger->info("i");
    log.logger->warn("w");
    log.logger->error("e");
    log.logger->critical("c");

    CHECK(log.out.str() == "t\ni\nw\n");
    CHECK(log.err.str() == "e\nc\n");
}
