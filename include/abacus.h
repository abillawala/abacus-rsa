#ifndef ABACUS_H
#define ABACUS_H

#include <vector>
#include <string>

class BigNum {
    private:
        std::vector<int> numberDigits;

        /**
         * @brief Private constructor for internal use. Creates a blank BigNum
         *        for internal arithmetic
         * 
        */
        explicit BigNum(bool);
        
        /**
         * @brief Trims leading zeroes
        */
        void trimLeadingZeros();

        /**
         * @brief 
         * 
         * @param other BigNum divisor
         * @param quotient empty BigNUm passed in by reference
         * @param remainder empty BigNum passed in by reference
         * @return
        */
        void divide(const BigNum& other, BigNum& quotient, BigNum& remainder) const;

    public:
        /**
         * @brief Default Constructor: Constructs a new BigNum object 
         *        representing zero.
        */
        BigNum();

        /**
         * @brief Constructs a new BigNum object.
         * 
         * @param intNumber An int type number.
        */
        BigNum(int intNumber);

        /**
         * @brief Constructs a new BigNum object.
         * 
         * @param intNumber An string type number.
        */
        BigNum(std::string stringNumber);

        /**
         * @brief Constructs a new BigNum object
         * 
         * @param charNumber A char type number
        */
        BigNum(const char* charNumber);

        /**
         * @brief Converts int type number into string type number.
         * 
         * @return number as a string.
        */
        std::string toString() const;

        /**
         * @brief Custom operator>. Defines greater than logic such that it 
         *        compares sizes and numeric value.
         * 
         * @param other BigNum object.
         * @return true if .this is strictly greater than other in both size 
         *         and numeric value.
        */
        bool operator>(const BigNum& other) const;

        /**
         * @brief Custom operator<. Defines less than logic such that it 
         *        compares sizes and numeric value.
         * 
         * @param other BigNum object.
         * @return true if .this is strictly less than other in both size and
         *         numeric value.
        */
        bool operator<(const BigNum& other) const;

        /**
         * @brief Custom operator==. Defines equal to logic such that it 
         *        compares sizes and numeric value.
         * 
         * @param other BigNum object.
         * @return true if .this is strictly equal to other in both size and
         *         numeric value.
        */
        bool operator==(const BigNum& other) const;
        
        /**
         * @brief Custom operator<=. Defines less than equal to logic such that it compares sizes
         *        and numeric value.
         * 
         * @param other BigNum object.
         * @return true if .this is less than or equal to other in both size and numeric 
         *         value.
        */
        bool operator<=(const BigNum& other) const;

        /**
         * @brief Custom operator>=. Defines less than equal to logic such that it compares sizes
         *        and numeric value.
         * 
         * @param other BigNum object.
         * @return true if .this is greater than or equal to other in both size and numeric 
         *         value.
        */
        bool operator>=(const BigNum& other) const;

        /**
         * @brief Custom operator+. Defines addition algorithm with carry
         *        variable to return a resulting BigNum.
         * 
         * @param other BigNum object
         * @return result BigNum object that is the sum of two BigNum objects
        */
        BigNum operator+(const BigNum& other) const;

        /**
         * @brief Custom operator-. Defines subtraction algorithm with borrow 
         *        variable to return a resulting BigNum. BigNum A - BigNum B, 
         *        where A > B.
         * 
         * @param other BigNum object
         * @return result BigNum object subtracting two BigNum objects.
        */
        BigNum operator-(const BigNum& other) const;

        /**
         * @brief Custom operator*. Defines multiplication algorithm with carry
         *        variable to return a resulting BigNum.
         * 
         * @param other BigNum object.
         * @return result BigNum object multiplying two BigNum objects.
        */
        BigNum operator*(const BigNum& other) const;

        /**
         * @brief Custom operator/. Defines division algorithm that returns 
         *        BigNum quotient of division.
         * 
         * @param other BigNum object.
         * @return quotient BigNum object dividing two BigNum objects.
        */
        BigNum operator/(const BigNum& other) const;

        /**
         * @brief Custom operator%. Defines module that represents the
         *        remainder of division algorithm.
         * 
         * @param other BigNum object.
         * @return remainder BigNum object of dividing two BigNum objects.
        */
        BigNum operator%(const BigNum& other) const;
};

#endif  // ABACUS_H