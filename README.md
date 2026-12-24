# Complex Matrix Project

A C++ project for parsing and working with matrices containing real and complex
numbers. A matrix is entered as rows separated by semicolons and cells separated
by spaces, enclosed in square brackets. For example:

```text
[1 2.13i -i;3-4i 0 5]
```

## Completed

- Added a `matrix` class with a fixed capacity of 100 rows by 100 columns.
- Added parsing and validation for the matrix text format, including complex
  number forms such as `i`, `-7i`, `1+i`, and `3.3-2.5i`.
- Added row and column count validation and an error message to `cerr` for
  invalid input. Validation and arithmetic errors throw `runtime_error("ERROR")`;
  `main` catches them and prints `ERROR`.
- Added `complexNumber::toString()` for formatting individual complex values
  and `matrix::toString()` for assembling them into the bracketed matrix format.
- Added `complexNumber` getters, arithmetic operators, powers, and roots.
- Added `matrix::getComplexDeterminant()` using pivoted elimination.
- Added matrix multiplication and a division method that checks dimensions
  and the divisor determinant, then calls the inverse placeholder.
- Added a `main` function that reads one matrix and one operation character,
  then dispatches to the corresponding operation method.
- Added `test_matrix.cpp` with 50 tests for parsing, input validation,
  dimension limits, and string formatting.
- Added `test_complex_number.cpp` with 23 tests for complex-number operations
  and their error cases.
- Added `test_determinant.cpp` for real and complex determinants, singular
  matrices, and non-square input.
- Added `test_multiplication_division.cpp` for real and complex products and
  division. Multiplication and division validation pass; successful division
  result cases remain failing until `inverseMatrix()` is implemented.

## Remaining work

- Implement `inverseMatrix()` so matrix division can produce a result.
- Implement matrix addition, subtraction, power, and transpose.
- Add the required user input handling inside operations that need a second
  matrix or a power value.
- Add tests for the remaining operations and their invalid-input cases.

The remaining operation methods are currently placeholders and return an empty
matrix.

## Run the tests

From the project directory:

```sh
g++ -std=c++11 -Wall -Wextra -pedantic test_matrix.cpp -o test_matrix
./test_matrix
g++ -std=c++11 -Wall -Wextra -pedantic test_complex_number.cpp -o test_complex_number
./test_complex_number
g++ -std=c++11 -Wall -Wextra -pedantic test_determinant.cpp -o test_determinant
./test_determinant
g++ -std=c++11 -Wall -Wextra -pedantic test_multiplication_division.cpp -o test_multiplication_division
./test_multiplication_division
./test_end_to_end.sh
```

The end-to-end script builds the application in a temporary directory and
checks command-line input, output, exit status, and error output for normal and
edge cases across the matrix operations.
