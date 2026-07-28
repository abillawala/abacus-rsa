#include "abacus.h"
#include <stdexcept>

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