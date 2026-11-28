include(FetchContent)

# Зависимости скачиваются архивами релизов и проверяются по SHA256:
# сборка воспроизводима, а подменённый архив не пройдёт проверку.
# Обновление версии = новая ссылка + новый хеш в одном PR.

set(FETCHCONTENT_QUIET ON)

# --- spdlog: логирование. Используем std::format вместо встроенного fmt, как требует ТЗ.
set(SPDLOG_USE_STD_FORMAT ON CACHE BOOL "" FORCE)
FetchContent_Declare(spdlog
    URL      https://github.com/gabime/spdlog/archive/refs/tags/v1.17.0.tar.gz
    URL_HASH SHA256=d8862955c6d74e5846b3f580b1605d2428b11d97a410d86e2fb13e857cd3a744
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

# --- toml++: разбор конфигурации (header-only).
FetchContent_Declare(tomlplusplus
    URL      https://github.com/marzer/tomlplusplus/archive/refs/tags/v3.5.1.tar.gz
    URL_HASH SHA256=4821c769370a6489b6a37814f16f3769eee0f2e733a5c129d5d99e2515a95c2b
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

# --- Boost: пока нужен только Program_options. Архив с поддержкой CMake позволяет
# собрать одну библиотеку, а не весь Boost.
set(BOOST_INCLUDE_LIBRARIES program_options CACHE STRING "" FORCE)
set(BOOST_ENABLE_CMAKE ON CACHE BOOL "" FORCE)
FetchContent_Declare(Boost
    URL      https://github.com/boostorg/boost/releases/download/boost-1.92.0/boost-1.92.0-cmake.tar.xz
    URL_HASH SHA256=9bed76128d4e46755dbe818487788c6fceb6f72b378f4daa49b7e1e600d9088d
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    EXCLUDE_FROM_ALL
)

FetchContent_MakeAvailable(spdlog tomlplusplus Boost)

if(MDE_BUILD_TESTS)
    FetchContent_Declare(Catch2
        URL      https://github.com/catchorg/Catch2/archive/refs/tags/v3.16.1.tar.gz
        URL_HASH SHA256=d16bd1b8b2364918bd472cb216394acb93bde6784890df0d91bccfb3f28d777d
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(Catch2)
    list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
endif()
