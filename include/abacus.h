#ifndef ABACUS_H
#define ABACUS_H

#include <vector>
#include <string>

class BigNum {
    private:
        std::vector<int> numberDigits;
    public:
        /**
         * @brief Default Constructor: Constructs a new BigNum object representing zero.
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
         * @brief Converts int type number into string type number.
         * 
         * @return number as a string.
        */
        std::string toString() const;
};

#endif  // ABACUS_H