cmake_minimum_required(VERSION 3.23)

project(market_data_engine
    VERSION 0.1.0
    DESCRIPTION "Инструменты обработки биржевых данных и бэктестинга"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Тип сборки" FORCE)
endif()

option(MDE_BUILD_TESTS "Собирать юнит-тесты" ON)

include(cmake/CompilerWarnings.cmake)
include(cmake/Dependencies.cmake)

# Вся логика живёт в библиотеке, чтобы тесты линковались с тем же кодом, что и приложение.
add_library(mde_core STATIC
    src/config/config.cpp
    src/io/file_scanner.cpp
    src/util/logger.cpp
    src/util/string_utils.cpp
)
target_include_directories(mde_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(mde_core
    PUBLIC
        spdlog::spdlog
        tomlplusplus::tomlplusplus
        Boost::program_options
)
mde_set_warnings(mde_core)

add_executable(csv_median_calculator src/main.cpp)
target_link_libraries(csv_median_calculator PRIVATE mde_core)
target_compile_definitions(csv_median_calculator PRIVATE MDE_VERSION="${PROJECT_VERSION}")
mde_set_warnings(csv_median_calculator)

if(MDE_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
