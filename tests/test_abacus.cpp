#include <catch2/catch_test_macros.hpp>
#include "abacus.h"

/*              Constructor and toString() Test Cases               */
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

/*              Addition custom operator Test Cases             */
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

/*               Comparison Operators Test Cases              */
TEST_CASE("Greater than with same length") {
    REQUIRE(BigNum("999") > BigNum("100"));
}

TEST_CASE("Not greater than with same length") {
    REQUIRE_FALSE(BigNum("100") > BigNum("999"));
}

TEST_CASE("Greater than with different lengths") {
    REQUIRE(BigNum("100") > BigNum("99"));
}

TEST_CASE("Not greater than with different lengths") {
    REQUIRE_FALSE(BigNum("99") > BigNum("100"));
}

TEST_CASE("Not greater than with same number") {
    REQUIRE_FALSE(BigNum("123") > BigNum("123"));
}

TEST_CASE("Less than with same length") {
    REQUIRE(BigNum("100") < BigNum("999"));
}

TEST_CASE("Not less than with same length") {
    REQUIRE_FALSE(BigNum("999") < BigNum("100"));
}

TEST_CASE("Less than with different lengths") {
    REQUIRE(BigNum("99") < BigNum("100"));
}

TEST_CASE("Not less than with different lengths") {
    REQUIRE_FALSE(BigNum("100") < BigNum("99"));
}

TEST_CASE("Not less than with same number") {
    REQUIRE_FALSE(BigNum("123") < BigNum("123"));
}

TEST_CASE("Equal to with the same number") {
    REQUIRE(BigNum("123") == BigNum("123"));
}

TEST_CASE("Equal to, different number and same length") {
    REQUIRE_FALSE(BigNum("123") == BigNum("456"));
}

TEST_CASE("Equal to,  different number and different length") {
    REQUIRE_FALSE(BigNum("12") == BigNum("345"));
}

/*              Subtraction custom operator Test Cases              */
TEST_CASE("Basic Subtraction with no borrow") {
    BigNum numA("579");
    BigNum numB("456");
    REQUIRE((numA - numB).toString() == "123");
}

TEST_CASE("Basic Subtraction with borrow") {
    BigNum numA("1000");
    BigNum numB("1");
    REQUIRE((numA - numB).toString() == "999");
}

TEST_CASE("Subtraction with zero") {
    BigNum numA("123");
    BigNum numB("0");
    REQUIRE((numA - numB).toString() == "123");
}

TEST_CASE("Equal Number subtraction") {
    BigNum numA("123");
    BigNum numB("123");
    REQUIRE((numA - numB).toString() == "0");
}

TEST_CASE("Subtraction with different lengths") {
    BigNum numA("1000");
    BigNum numB("999");
    REQUIRE((numA - numB).toString() == "1");
}

TEST_CASE("Subtracting larger number") {
    BigNum numA("123");
    BigNum numB("456");
    REQUIRE_THROWS(numA - numB);
}

/*          Multiplication Algorithm Tests          */
TEST_CASE("Basic multiplication with same number of digits") {
    BigNum numA("12");
    BigNum numB("34");
    REQUIRE((numA * numB).toString() == "408");
}

TEST_CASE("Basic multiplication with different number of digits") {
    BigNum numA("123");
    BigNum numB("45");
    REQUIRE((numA * numB).toString() == "5535");
}

TEST_CASE("Multiplication by zero") {
    BigNum numA("123");
    BigNum numB("0");
    REQUIRE((numA * numB).toString() == "0");
}

TEST_CASE("Multiplication by one") {
    BigNum numA("123");
    BigNum numB("1");
    REQUIRE((numA * numB).toString() == "123");
}

TEST_CASE("Single digit multiplication") {
    BigNum numA("7");
    BigNum numB("9");
    REQUIRE((numA * numB).toString() == "63");
}

TEST_CASE("Multiplication with large numbers") {
    BigNum numA("999");
    BigNum numB("999");
    REQUIRE((numA * numB).toString() == "998001");
}

TEST_CASE("Multiplication of two zeros") {
    BigNum numA("0");
    BigNum numB("0");
    REQUIRE((numA * numB).toString() == "0");
}

/*               Divde Algorithm Tests                   */
TEST_CASE("Basic division return quotient") {
    BigNum numA("1234");
    BigNum numB("13");
    REQUIRE((numA / numB).toString() == "94");
}

TEST_CASE("Basic modulo") {
    BigNum numA("1234");
    BigNum numB("13");
    REQUIRE((numA % numB).toString() == "12");
}

TEST_CASE("Divide by one") {
    BigNum numA("123");
    BigNum numB("1");
    REQUIRE((numA / numB).toString() == "123");
}

TEST_CASE("Modulo by one") {
    BigNum numA("123");
    BigNum numB("1");
    REQUIRE((numA % numB).toString() == "0");
}

TEST_CASE("A equals B") {
    BigNum numA("12");
    BigNum numB("12");
    REQUIRE((numA / numB).toString() == "1");
}

TEST_CASE("A less than B") {
    BigNum numA("5");
    BigNum numB("13");
    REQUIRE((numA / numB).toString() == "0");
}

TEST_CASE("A less than B modulo") {
    BigNum numA("5");
    BigNum numB("13");
    REQUIRE((numA % numB).toString() == "5");
}

TEST_CASE("Divide by zero") {
    BigNum numA("12");
    BigNum numB("0");
    REQUIRE_THROWS(numA / numB);
}

TEST_CASE("Large Number division") {
    BigNum numA("98901");
    BigNum numB("999");
    REQUIRE((numA / numB).toString() == "99");
}