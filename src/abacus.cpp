#include "abacus.h"
#include <stdexcept>
#include <algorithm>

/**
 * @brief Private constructor for internal use. Creates a blank BigNum for 
 *        internal arithmetic
*/
BigNum::BigNum(bool) {
    // intentionaly left empty to create blank BigNum
}

/**
 * @brief Trims leading zeroes
 */
void BigNum::trimLeadingZeros() {
    while (numberDigits.size() > 1 && numberDigits.back() == 0) {
        numberDigits.pop_back();
    }
}

/**
 * @brief 
 * 
 * @param other BigNum divisor
 * @param quotient empty BigNum passed in by reference
 * @param remainder empty BigNum passed in by reference
 * @return
*/
void BigNum::divide(const BigNum& other, BigNum& quotient, BigNum& remainder) const {
    // Edge Case: divide by 0
    if(other.numberDigits.size() == 1 &&  other.numberDigits[0] == 0) {
        throw std::invalid_argument("Invalid argument: Can't divide by zero.");
    }

    // Edge Case: A < B for A / B
    if(*this < other) {
        quotient = BigNum();
        remainder = *this;
        return;
    }

    size_t sizeA = numberDigits.size();

    // initialize quotient vector
    for(size_t i = 0; i < sizeA; i++) {
        quotient.numberDigits.push_back(0);
    }
    
    for(size_t i = sizeA; i-- > 0;) {
        remainder = remainder * BigNum(10) + BigNum(numberDigits[i]);

        size_t bestEstimation = 0;
        // estimation check
        for(size_t digit = 0; digit <= 9; digit++) {
            if (other * BigNum((int)digit) <= remainder) {
                bestEstimation = digit;
            }
        }

        quotient.numberDigits[i] = bestEstimation;
        remainder = remainder - (other * BigNum((int)bestEstimation));
    }

    quotient.trimLeadingZeros();
    remainder.trimLeadingZeros();
}

/**
 * @brief Default Constructor: Constructs a new BigNum object representing
 *        zero.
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

/**
 * @brief Custom operator>. Defines greater than logic such that it compares 
 *        sizes and numeric value.
 * 
 * @param other BigNum object.
 * @return true if .this is strictly greater than other in both size and 
 *         numeric value.
*/
bool BigNum::operator>(const BigNum& other) const {
    if (numberDigits.size() < other.numberDigits.size()) return false;
    else if (numberDigits.size() > other.numberDigits.size()) return true;
    else if (numberDigits.size() == other.numberDigits.size()) {
        for (size_t i = numberDigits.size(); i-- > 0;) {
            if (numberDigits[i] > other.numberDigits[i]) {
                return true;
            }
            else if (numberDigits[i] < other.numberDigits[i]) {
                return false;
            }
        }
    }
    return false;
}

/**
 * @brief Custom operator<. Defines less than logic such that it compares sizes
 *        and numeric value.
 * 
 * @param other BigNum object.
 * @return true if .this is strictly less than other in both size and numeric 
 *         value.
*/
bool BigNum::operator<(const BigNum& other) const {
    if (numberDigits.size() < other.numberDigits.size()) return true;
    else if (numberDigits.size() > other.numberDigits.size()) return false;
    else if (numberDigits.size() == other.numberDigits.size()) {
        for (size_t i = numberDigits.size(); i-- > 0;) {
            if (numberDigits[i] > other.numberDigits[i]) {
                return false;
            }
            else if (numberDigits[i] < other.numberDigits[i]) {
                return true;
            }
        }
    }
    return false;
}

/**
 * @brief Custom operator==. Defines equal to logic such that it compares sizes
 *        and numeric value.
 * 
 * @param other BigNum object.
 * @return true if .this is strictly equal to other in both size and numeric 
 *         value.
*/
bool BigNum::operator==(const BigNum& other) const {
    if (numberDigits.size() == other.numberDigits.size()) {
        for (size_t i = 0; i < numberDigits.size(); i++) {
            if (numberDigits[i] != other.numberDigits[i]) {
                return false;
            }
        }
        return true;
    }
    return false;
}

/**
 * @brief Custom operator<=. Defines less than equal to logic such that it compares sizes
 *        and numeric value.
 * 
 * @param other BigNum object.
 * @return true if .this is less than or equal to other in both size and numeric 
 *         value.
*/
bool BigNum::operator<=(const BigNum& other) const {
    return (*this < other) || (*this == other);
}

/**
 * @brief Custom operator>=. Defines less than equal to logic such that it compares sizes
 *        and numeric value.
 * 
 * @param other BigNum object.
 * @return true if .this is greater than or equal to other in both size and numeric 
 *         value.
*/
bool BigNum::operator>=(const BigNum& other) const {
    return (*this > other) || (*this == other);
}

/**
 * @brief Custom operator+. Defines addition algorithm with carry variable to 
 *        return a resulting BigNum.
 * 
 * @param other BigNum object
 * @return result BigNum object that is the sum of two BigNum objects
*/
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

/**
 * @brief Custom operator-. Defines subtraction algorithm with borrow 
 *        variable to return a resulting BigNum. BigNum A - BigNum B, 
 *        where A > B.
 * 
 * @param other BigNum object
 * @return result BigNum object subtracting two BigNum objects.
*/
BigNum BigNum::operator-(const BigNum& other) const {
    // Error Case: for A - B, B > A
    if (other > *this) {
        throw std::invalid_argument("Invalid argument: Can't subtract by a larger value, no negative results.");
    }
    
    BigNum result(true);        // created empty BigNum, to be populated
    int borrow = 0;

    for(size_t i = 0; i < numberDigits.size(); i++) {
        int digitA = (i < numberDigits.size()) ? numberDigits[i] : 0;
        int digitB = (i < other.numberDigits.size()) ? other.numberDigits[i] : 0;
        int digitSubtraction = digitA - digitB - borrow;

        if(digitSubtraction < 0) {
            borrow = 1;
            result.numberDigits.push_back(digitSubtraction + 10);
        }
        else {
            borrow = 0;
            result.numberDigits.push_back(digitSubtraction);
        }
    }
    result.trimLeadingZeros();
    return result;
}

/**
 * @brief Custom operator*. Defines multiplication algorithm with carry
 *        variable to return a resulting BigNum.
 * 
 * @param other BigNum object.
 * @return result BigNum object multiplying two BigNum objects.
*/
BigNum BigNum::operator*(const BigNum& other) const {
    size_t sizeA = numberDigits.size();
    size_t sizeB = other.numberDigits.size();
    BigNum result(true);
    for (size_t i = 0; i < (sizeA + sizeB); i++) {
        result.numberDigits.push_back(0);
    }

    int carry = 0;
    for (size_t i = 0; i < sizeB; i++) {
        carry = 0;
        for (size_t j = 0; j < sizeA; j++) {
            size_t pos = i + j;
            int product = (other.numberDigits[i] * numberDigits[j]) 
                           + result.numberDigits[pos] + carry;
            result.numberDigits[pos] = product % 10;
            carry = product / 10;
        }

        if (carry != 0) {
            result.numberDigits[i + sizeA] = carry;
        }
    }

    result.trimLeadingZeros();
    return result;
}

/**
 * @brief Custom operator/. Defines division algorithm that returns 
 *        BigNum quotient of division.
 * 
 * @param other BigNum object.
 * @return quotient BigNum object dividing two BigNum objects.
*/
BigNum BigNum::operator/(const BigNum& other) const {
    BigNum quotient(true), remainder(true);
    divide(other, quotient, remainder);
    return quotient;
}

/**
 * @brief Custom operator%. Defines module that represents the
 *        remainder of division algorithm.
 * 
 * @param other BigNum object.
 * @return remainder BigNum object of dividing two BigNum objects.
*/
BigNum BigNum::operator%(const BigNum& other) const {
    BigNum quotient(true), remainder(true);
    divide(other, quotient, remainder);
    return remainder;
}