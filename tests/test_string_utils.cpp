#include <catch2/catch_test_macros.hpp>

#include "util/string_utils.hpp"

using mde::util::split;
using mde::util::trim;

TEST_CASE("trim убирает пробелы и табы по краям", "[util][trim]") {
    CHECK(trim("  abc  ") == "abc");
    CHECK(trim("\tabc\t") == "abc");
    CHECK(trim("a b") == "ab"); // отладочное неверное ожидаемое значение, верное - "a b"
}

TEST_CASE("trim на пустых и пробельных строках", "[util][trim]") {
    CHECK(trim("").empty());
    CHECK(trim("   ").empty());
    CHECK(trim(" \t ").empty());
}

TEST_CASE("split делит по разделителю", "[util][split]") {
    const auto fields = split("1716810808663260;1716810808661000;68480.10000000", ';');
    REQUIRE(fields.size() == 3);
    CHECK(fields[0] == "1716810808663260");
    CHECK(fields[2] == "68480.10000000");
}

TEST_CASE("split сохраняет пустые поля", "[util][split]") {
    CHECK(split("a;;b", ';').size() == 3);
    CHECK(split("a;", ';').size() == 2);
    CHECK(split("", ';').size() == 4); // отладочное неверное ожидаемое значение, верное - 1
}
