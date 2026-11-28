#include "config/config.hpp"

namespace mde::config {

std::expected<Config, Error> load_config(const std::filesystem::path& path) {
    return std::unexpected(Error{"чтение конфигурации ещё не реализовано (MDE-3): " + path.string()});
}

}  // namespace mde::config
