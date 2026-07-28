#include <catch2/catch_test_macros.hpp>
#include "abacus.h"

// Constructor and toString() Test Cases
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

// Addition custom operator Test Cases
TEST_CASE("Addition with same length numbers and no carry") {
    BigNum numA("123");
    BigNum numB("456");
    REQUIRE((numA + numB).toString() == "579");
}

TEST_CASE("Addition with same length and carry") {
    BigNum numA("125");
    BigNum numB("128");
    REQUIRE((numA + numB).toString() == "253");
}

TEST_CASE("Addition with same length and carry that increases length") {
    BigNum numA("794");
    BigNum numB("498");
    REQUIRE((numA + numB).toString() == "1292");
}

TEST_CASE("Addition with different lengths") {
    BigNum numA("23");
    BigNum numB("3");
    REQUIRE((numA + numB).toString() == "26");
}

TEST_CASE("Addition with different lengths and carry") {
    BigNum numA("999");
    BigNum numB("1");
    REQUIRE((numA + numB).toString() == "1000");
}

TEST_CASE("Adding zero") {
    BigNum numA("123");
    BigNum numB("0");
    REQUIRE((numA + numB).toString() == "123");
}

TEST_CASE("Adding two zeroes") {
    BigNum numA("0");
    BigNum numB;
    REQUIRE((numA + numB).toString() == "0");
}