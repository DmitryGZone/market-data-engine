#include "util/logger.hpp"

#include <format>
#include <mutex>
#include <utility>

#include <spdlog/sinks/base_sink.h>
#include <spdlog/sinks/stdout_sinks.h>
#include <spdlog/spdlog.h>

namespace mde::util {

namespace {

constexpr std::string_view kLoggerName = "mde";

// Пропускает во вложенный приёмник только сообщения ниже порога.
// У стандартных приёмников spdlog есть только нижняя граница уровня, а нам нужна верхняя:
// иначе error попадёт и в stdout, и в stderr.
class BelowLevelSink final : public spdlog::sinks::base_sink<std::mutex> {
public:
    BelowLevelSink(spdlog::sink_ptr inner, spdlog::level::level_enum threshold)
        : inner_(std::move(inner)), threshold_(threshold) {}

protected:
    void sink_it_(const spdlog::details::log_msg& msg) override {
        if (msg.level < threshold_) {
            inner_->log(msg);
        }
    }

    void flush_() override { inner_->flush(); }

    // Форматирует вложенный приёмник, поэтому шаблон и форматтер передаём ему.
    void set_pattern_(const std::string& pattern) override { inner_->set_pattern(pattern); }

    void set_formatter_(std::unique_ptr<spdlog::formatter> formatter) override {
        inner_->set_formatter(std::move(formatter));
    }

private:
    spdlog::sink_ptr inner_;
    spdlog::level::level_enum threshold_;
};

}  // namespace

std::expected<LoggingSettings, Error> parse_logging_settings(const toml::table& root) {
    LoggingSettings settings;

    const toml::node* section = root.get("logging");
    if (section == nullptr) {
        return settings;
    }
    const toml::table* logging = section->as_table();
    if (logging == nullptr) {
        return std::unexpected(Error{"конфигурация: [logging] должна быть таблицей"});
    }

    if (const toml::node* level = logging->get("level")) {
        const auto value = level->value<std::string>();
        if (!value) {
            return std::unexpected(Error{"конфигурация: logging.level должен быть строкой"});
        }
        settings.level = spdlog::level::from_str(*value);
    }

    if (const toml::node* pattern = logging->get("pattern")) {
        auto value = pattern->value<std::string>();
        if (!value) {
            return std::unexpected(Error{"конфигурация: logging.pattern должен быть строкой"});
        }
        settings.pattern = std::move(*value);
    }

    return settings;
}

std::shared_ptr<spdlog::logger> make_logger(const LoggingSettings& settings, spdlog::sink_ptr out_sink,
                                            spdlog::sink_ptr err_sink) {
    err_sink->set_level(spdlog::level::err);
    auto out = std::make_shared<BelowLevelSink>(std::move(out_sink), spdlog::level::err);

    auto logger = std::make_shared<spdlog::logger>(std::string{kLoggerName},
                                                   spdlog::sinks_init_list{std::move(out), std::move(err_sink)});
    logger->set_level(settings.level);
    logger->set_pattern(settings.pattern);
    // Ошибки должны оказаться на экране сразу, даже если дальше приложение упадёт.
    logger->flush_on(spdlog::level::err);
    return logger;
}

void init_logger(const LoggingSettings& settings) {
    auto logger = make_logger(settings, std::make_shared<spdlog::sinks::stdout_sink_mt>(),
                              std::make_shared<spdlog::sinks::stderr_sink_mt>());
    spdlog::set_default_logger(std::move(logger));
}

}  // namespace mde::util
