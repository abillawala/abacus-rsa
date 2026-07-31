# Design Document

## Project Name
Working name of Abacus-RSA

## Language
This arithmetic engine will use C++ because it doesn't have a built in arbitrary percision library that can handle large number operations. Operation overloading will allow for custom arithmetic logic that will blend smoothly with predefined operations.

## Data Structure
Using a vector structure will handle abacus computations with the most simplicity. Each element in std::vector<int> is a digit 0-9 and index 0 represents the ones place and increases by 10 to the right. I will use int type because in an abacus each value is represented by an integer 0-9 and RSA works in whole numbers. Each index holds a digit 0-9 and not bead states seen on an abacus because that represents a physical detail, only the resulting digit value is stored.

## Addition Algorithm
999 + 1 \
![Addition Example](./wireframes/addition_algorithm.svg)

### Steps:
1. Assign the variables A and B to 999 and 1 respectively
2. Looking at the first column (ones), add the two values. Since 9 + 1 is 10, fill the carry box with 1 and the result is 0.
3. Since there is a carry value add the 1 to the next column in A. We get 9 + 1,  fill the carry box with 1 and the result is 00.
4. For the final column repeat the same process as done for the previous columns and we get 000 and a carry value again
5. since neither A nor B have a value we append 1 to [0,0,0] to get a result of [0,0,0,1], which reads as the number 1000.
### General Addition Algorithm Notes
- The carry column will be tracked with a simple int carry variable that is updated after each iteration.
- When the BigNum objects have different lengths, if an index doesn't exist for one BigNum, the algorithm should treat this as a 0.
- At each column the sum is the digit from the first BigNum at that index, the digit from the second BigNum at that index and the carry from the previous column.
- At each index of the result vector, the numeric value will represent the result that will be in that digit place of the final answer
- The carry variable will include a value that needs to be added to the next column
- when the loop ends and there is a remaining carry, the final value in the vector will be whatever that final carry is.
- Created private BigNum(bool) constructor to create empty BigNum that can hold the result. The public constructors always push at least one digit and to build the result we need to start with an empty BigNum.
- Adding explicit to private constructor so char type inputs into the constructor would refer to the private constructor which is inaccessible and cause the algorithm to stop running. 
  - Added char type input for a constructor that delegates to the string type input constructor to handle string literals

## Subtraction Algorithm
1000 - 1 \
![Subtraction Example](./wireframes/subtraction_algorithm.svg)

### Steps:
1. Assign the variables A and B to 1000 and 1 respectively
2. Looking at the first column (ones), add the two values. In order to complete the operation, 0 - 1 we need to borrow a 1 from the next column, so but a 1 in the first borrow column. 10 - 1 is 9 and put that in the first result column.
3. The next column was 0 and gave a borrow so technically is -1. Then we borrow from the next column to subtract 1, we have the operation 10 - 0 - 1 = 0.
4. For the third column, it is the same. It was  0 and gave a borrow so technically is -1. Then we borrow from the next column to subtract 1, we have the operation 10 - 0 - 1 = 0.
5. The final index, 4, was 1, gave away a borrow so we have 0. 0 − 0 = 0. Done and Result [9,9,9,0] and trim any and all leading zeros giving the number, 999.
### General Subtraction Algorithm Notes
- To ensure for sufficient values for RSA, this algorithm will throw an exception when the value being subtracted is greater than the value it is being subtracted from. 
- Borrow is going to be a basic int type, if inorder to subtract the digit has to borrow, borrow will be one and saved for the next digit and subtraction with the borrow will proceed. At the next digit the subtraction will be updated to include +1 fromt the borrow.
- digitA - digitB - borrow is negative then add 10 and borrow from the next column. Otherewise set borrow to 0.
- If a number is shrunk and there are leading zeros, a helper function trimLeadingZeros() will trim the zeros.

## BigNum Class
This is purely a math utility and has no knowledge of RSA. It's main responsiblity is representing and operationing on a large number.
- Store digits (as std::vector<int>)
- construction from int or a string
- add, subtract, multiply, divide
- compare with another BigNum
- Print itself as a string
### Edge Cases
- When encountering a negative number the algorithm will throw an invalid argument error.

## RSA Class
This class relies on BigNum but doesn't need to know the interal logic of its methods. Its main responsiblity is encryption and decryption using RSA
- Generate keys
- Encrypt a message
- Decrypt a message
- Encode a string into a number (so you can encrypt text)
- Decode a number back into a string

## Multiplication Algorithm
123 * 45 \
![Multiplication example](./wireframes/multiplication_algorithm.svg)

### Steps:
1. A = 123 as [3,2,1], B = 45 as [5,4]. Result is zeros, size m+n=5 because that is the maximum possible size of result. The outer loop goes through B digits, inner loop through A digits.
2. At index 0 of result we mulitply 5 * 3 + R[0] = 15. We store 15 % 10 = 5 at R[0] and carry 1 forward.
3. At index 1 of result we mulitply 5 * 2 + R[1] + carry 1 = 11. We store 1 at R[1], carry 1 forward.
4. At index 2 of result we mulitply 5 * 1 + R[2] + carry 1 = 6. We store 6 at R[1].
5. Now we move onto the next index of B, which is 4. At index = i + j = 1 we mulitply 4 * 3 + R[1] = 13. We store 3 at R[1], carry 1 forward.
6. At index 2 of result we multiply 4 * 2 + R[2] + carry 1 = 15. We store 5 at R[2] and carry 1 forward.
7. At index 3 of result we multiply 4 * 1 + R[3] + carry 1 = 5. We store 5 at R[3] and we've reached the end of both numbers.
8. Result holds [5, 3, 5, 5, 0]. Trimming the leading zero this represents the number 5535.
### General Multiplication Algorithm Notes
- The carry variable will be tracked with a simple int carry variable that is updated after each iteration. It will the result of the multiplication and addition of the result at that index / 10.
- The order of iteration will be represented by a nested for loop. THe outer loop will go through B digits and the inner loop through A digits.
- Any leading zeros will be trimmed.
- Each partial product lands at position i + j in the result vector, not just position i or j. 
- Result vector starts as a vector of zeros with size m + n where m and n are the sizes of A and B.

## Division Algorithm
1292 / 4 \
![Division example](./wireframes/multiplication_algorithm.svg)

### Steps:
1. Result starts as zeros and the remainder is 0. Division goes from right to left in the vector. So we will go from index 3 down to 0.
2. At index 3 of result, remainder is 0 * 10 + A[3] = 1. 4 goes into 1, zero times. So R[3] = 0 and remainder = 1 - 4 * 0 = 1.
3. At index 2 of result, remainder is 1 * 10 + A[2] = 12. 4 goes into 12, 3 times with no remainder. So R[2] = 3 and remainder = 12 - 4 * 3 = 0.
4. At index 1 of result, remainder is 0 * 10 + A[1] = 9. 4 goes into 9, 2 times with a remainder of 1. So R[1] = 2 and remainder = 1.
5. At index 0 of result, remainder is 1 * 10 + A[0] = 12. 4 goes into 12, 3 times with no remainder, so R[0] = 3 and remainder = 0.
6. Result holds [3, 2, 3, 0]. Trimming the leading zero this represents the number 323.
### General Division Algorithm Notes
- The algorithm will iterate from right to left, so the algorithm will start from the the right most index of A and go down till index 0.
- The remainder is a BigNum object that starts at zero. At each iteration remainder = remainder * BigNum(10) + BigNum(nextDigit).
- Estimate of result digit
  - trial subtraction: repeatedly subtract the divisor from the remainder until subtracting yeilds a negative answer. This is highly inefficent because with RSA, the numbers get large (ex 9999999 / 3) which would take thousands of iterations.
  - 0-9 loop (implemented version): keep a best variable such that it is the largest number that satisfies the comparison, divisor * digit <= remainder. That is at most 10 iterations per digit regardless of how large the number is.
- Verification of estimation: If remainder - (divisor * best) < divisor and divisor * best <= remainder
- When the result digit is found, remainder = remainder - (divisor * best)
- Edge Cases:
  - When dividing by zero: throw invalid argument
  - When A == B: then return 1
  - When A < B: return A