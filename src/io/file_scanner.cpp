#include "io/file_scanner.hpp"

namespace mde::io {

std::expected<std::vector<std::filesystem::path>, Error>
find_csv_files(const std::filesystem::path& dir, std::span<const std::string> /*masks*/) {
    return std::unexpected(Error{"поиск файлов ещё не реализован (MDE-4): " + dir.string()});
}

}  // namespace mde::io
