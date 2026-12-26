# Complex Matrix Project

A C++ program for parsing and operating on matrices whose entries are real or
complex numbers. Matrices have a maximum capacity of 100 rows by 100 columns.

## Input format

Enter a matrix on the first line. Enclose it in square brackets, separate
columns with spaces, and separate rows with semicolons:

```text
[1 2.13i -i;3-4i 0 5]
```

Supported complex values include real numbers (`-2.5`), imaginary values
(`i`, `-7i`, `9.3i`), and combined values (`1+i`, `23-12i`).

On the next line, enter one operation:

| Symbol | Operation | Additional input |
| --- | --- | --- |
| `+` | Add another matrix | A matrix on the next line |
| `-` | Subtract another matrix | A matrix on the next line |
| `*` | Multiply by another matrix | A matrix on the next line |
| `/` | Divide by another matrix (multiply by its inverse) | A matrix on the next line |
| `^` | Raise the matrix to a positive integer power | The power on the next line |
| `T` | Transpose | None |
| `D` | Calculate the complex determinant | None |
| `I` | Calculate the inverse | None |

Results are printed in the same bracketed matrix format, except determinants,
which are printed as complex values. Invalid input, incompatible dimensions,
singular matrices, or unsupported operations produce `ERROR` on standard error.

## Build and run

```sh
g++ -std=c++11 -Wall -Wextra -pedantic matrix.cpp -o matrix
./matrix
```

## Tests

Run all standalone test programs:

```sh
g++ -std=c++11 -Wall -Wextra -pedantic test_matrix.cpp -o test_matrix
./test_matrix
g++ -std=c++11 -Wall -Wextra -pedantic test_complex_number.cpp -o test_complex_number
./test_complex_number
g++ -std=c++11 -Wall -Wextra -pedantic test_determinant.cpp -o test_determinant
./test_determinant
g++ -std=c++11 -Wall -Wextra -pedantic test_multiplication_division.cpp -o test_multiplication_division
./test_multiplication_division
g++ -std=c++11 -Wall -Wextra -pedantic test_add.cpp -o test_add
./test_add
g++ -std=c++11 -Wall -Wextra -pedantic test_subtract.cpp -o test_subtract
./test_subtract
g++ -std=c++11 -Wall -Wextra -pedantic test_power.cpp -o test_power
./test_power
g++ -std=c++11 -Wall -Wextra -pedantic test_transpose_inverse.cpp -o test_transpose_inverse
./test_transpose_inverse
./test_end_to_end.sh
```

The end-to-end script compiles the application in a temporary directory and
checks command-line input, output, exit status, and error output across normal
and edge cases.
