#include <cstdlib>
#include <exception>

#include <spdlog/spdlog.h>

int main(int /*argc*/, char* /*argv*/[]) {
    // Формат как в specs.md, раздел 5.3.
    spdlog::set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l] %v");

    // Последний рубеж: по ТЗ приложение не должно падать ни на каких входных данных.
    // Модули возвращают ошибки через std::expected; сюда должны долетать только неожиданные исключения.
    try {
        spdlog::info("Запуск приложения csv_median_calculator v{}", MDE_VERSION);

        // TODO(MDE-3): аргументы командной строки и конфигурация
        // TODO(MDE-4): поиск входных файлов
        // TODO(MDE-6..9): чтение, сортировка, медиана, запись результата

        spdlog::info("Завершение работы");
        return EXIT_SUCCESS;
    } catch (const std::exception& e) {
        spdlog::critical("Непредвиденная ошибка: {}", e.what());
    } catch (...) {
        spdlog::critical("Непредвиденная ошибка неизвестного типа");
    }
    return EXIT_FAILURE;
}
