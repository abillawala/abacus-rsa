#ifndef ABACUS_H
#define ABACUS_H

#include <vector>
#include <string>

class BigNum {
    private:
        std::vector<int> numberDigits;

        /**
         * @brief Private constructor for internal use. Creates a blank BigNum for internal arithmetic
         * 
        */
        explicit BigNum(bool);
        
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

        // Custom operator+
        BigNum operator+(const BigNum& other) const;
};

#endif  // ABACUS_H