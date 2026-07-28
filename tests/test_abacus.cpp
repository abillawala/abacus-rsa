#include <catch2/catch_test_macros.hpp>
#include "abacus.h"

TEST_CASE("Default constructor represents zero") {
    BigNum num;
    REQUIRE(num.toString() == "0");
}

TEST_CASE("Int constructor with zero") {
    BigNum num(0);
    REQUIRE(num.toString() == "0");
}

TEST_CASE("Int constructor with positive number") {
    BigNum num(123);
    REQUIRE(num.toString() == "123");
}

TEST_CASE("Int constructor with negative throws") {
    REQUIRE_THROWS(BigNum(-1));
}

TEST_CASE("String constructor with valid number") {
    BigNum num("456");
    REQUIRE(num.toString() == "456");
}

TEST_CASE("String constructor with non-numeric throws") {
    REQUIRE_THROWS(BigNum("abc"));
}

TEST_CASE("String constructor with empty string throws") {
    REQUIRE_THROWS(BigNum(""));
}