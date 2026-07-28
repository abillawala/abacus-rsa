#include "abacus.h"
#include <stdexcept>
#include <algorithm>

/**
 * @brief Private constructor for internal use. Creates a blank BigNum for internal arithmetic
*/
BigNum::BigNum(bool) {
    // intentionaly left empty to create blank BigNum
}

/**
 * @brief Default Constructor: Constructs a new BigNum object representing zero.
*/
BigNum::BigNum() {
    numberDigits.push_back(0);
}

/**
 * @brief Constructs a new BigNum object.
 * 
 * @param intNumber An int type number.
*/
BigNum::BigNum(int intNumber) { 
    //Edge Case: Negative number
    if ( intNumber < 0) {
        throw std::invalid_argument("Invalid argument: Expecting a nonnegative number");
    }
    
    // Edge Case: intNumber = 0
    if (intNumber == 0) {
        numberDigits.push_back(intNumber);
        return;
    }

    while (intNumber > 0) {
        int digit = intNumber % 10;
        numberDigits.push_back(digit);
        intNumber /= 10;
    }
}

/**
 * @brief Constructs a new BigNum object.
 * 
 * @param intNumber An string type number.
*/
BigNum::BigNum(std::string stringNumber) {
    // Edge Case: empty string
    if(stringNumber.empty()) {
        throw std::invalid_argument("Invalid argument: String cannot be empty");
    }
    
    for (auto it = stringNumber.rbegin(); it != stringNumber.rend(); ++it) {
        // Edge Case: stringNumber contains non-decimal characters
        if (isdigit(*it)) {
            int intDigit = *it - '0';
            numberDigits.push_back(intDigit);
        }
        else {
            throw std::invalid_argument("Invalid argument: Expecting only numeric characters");
        }
    }
}

/**
 * @brief Constructs a new BigNum object
 * 
 * @param charNumber A char type number
*/
BigNum::BigNum(const char* charNumber) : BigNum(std::string(charNumber)) {
}

/**
 * @brief Converts int type number into string type number.
 * 
 * @return number as a string.
*/
std::string BigNum::toString() const {
    std::string stringNumber = "";
    for (auto it = numberDigits.rbegin(); it != numberDigits.rend(); ++it) {
        std::string stringDigit = std::to_string(*it);
        stringNumber.append(stringDigit);
    }
    return stringNumber;
}

 // Custom operator+
 BigNum BigNum::operator+(const BigNum& other) const {
    BigNum result(true);    // created empty BigNum, to be populated
    int carry = 0;

    size_t maxLength = std::max(numberDigits.size(), other.numberDigits.size());

    for(size_t i = 0; i < maxLength; i++) {
        int digitA = (i < numberDigits.size()) ? numberDigits[i] : 0;
        int digitB = (i < other.numberDigits.size()) ? other.numberDigits[i] : 0;
        int digitSum = digitA + digitB + carry;
        if(digitSum >= 10) {
            carry = 1;
            result.numberDigits.push_back(digitSum - 10);
        }
        else {
            carry = 0;
            result.numberDigits.push_back(digitSum);
        }
    }

    if (carry == 1) {
        result.numberDigits.push_back(1);
    }

    return result;
 }