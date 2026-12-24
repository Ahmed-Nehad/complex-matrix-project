// Test file for class complexNumber.
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

#define MATRIX_TEST
#include "matrix.cpp"

using namespace std;

int passedCount = 0;
int totalCount = 0;

void printComplex(const complexNumber& c)
{
    float r = c.getReal();
    float im = c.getImag();
    if (fabs(r) < 1e-5f) r = 0.0f;
    if (fabs(im) < 1e-5f) im = 0.0f;

    cout << r;
    if (im >= 0.0f)
        cout << "+" << im << "i";
    else
        cout << im << "i";
}

bool isClose(const complexNumber& a, const complexNumber& b, float eps = 1e-4f)
{
    return (fabs(a.getReal() - b.getReal()) < eps &&
        fabs(a.getImag() - b.getImag()) < eps);
}

void checkCase(const string& name,
    const complexNumber& actual,
    const complexNumber& expected)
{
    totalCount++;
    cout << "[Test " << totalCount << "] " << name << endl;
    cout << "  Expected: ";
    printComplex(expected);
    cout << " | Actual: ";
    printComplex(actual);
    cout << " -> ";

    if (isClose(actual, expected))
    {
        cout << "PASS" << endl;
        passedCount++;
    }
    else
    {
        cout << "FAIL" << endl;
    }
}

void checkError(const string& name, int errorCase)
{
    totalCount++;
    cout << "[Test " << totalCount << "] " << name << endl;
    cout << "  Expected: runtime_error | Actual: ";

    try
    {
        complexNumber res;
        if (errorCase == 1)
            res = complexNumber(3, 4) / complexNumber(0, 0);
        else if (errorCase == 2)
            res = (complexNumber(0, 0) ^ -2.0f);
        else if (errorCase == 3)
            res = complexNumber(3, 4).root(0.0f);

        cout << "no error (returned ";
        printComplex(res);
        cout << ") -> FAIL" << endl;
    }
    catch (const runtime_error& e)
    {
        if (string(e.what()) == "ERROR")
        {
            cout << "caught \"" << e.what() << "\" -> PASS" << endl;
            passedCount++;
        }
        else
        {
            cout << "caught \"" << e.what() << "\" -> FAIL" << endl;
        }
    }
}

int main()
{
    cout << "=== Testing class complexNumber (Standalone) ===" << endl << endl;

    // 1. Constructors & Getters
    checkCase("Default constructor ()",
        complexNumber(),
        complexNumber(0, 0));

    checkCase("Single-argument constructor (5)",
        complexNumber(5),
        complexNumber(5, 0));

    checkCase("Two-argument constructor (3, -4)",
        complexNumber(3, -4),
        complexNumber(3, -4));

    // 2. Addition & Subtraction
    checkCase("Add: (3+4i) + (1-2i)",
        complexNumber(3, 4) + complexNumber(1, -2),
        complexNumber(4, 2));

    checkCase("Add canceling imag: (2+3i) + (5-3i)",
        complexNumber(2, 3) + complexNumber(5, -3),
        complexNumber(7, 0));

    checkCase("Sub: (3+4i) - (1-2i)",
        complexNumber(3, 4) - complexNumber(1, -2),
        complexNumber(2, 6));

    // 3. Multiplication
    checkCase("Mul: (3+4i) * (1+2i)",
        complexNumber(3, 4) * complexNumber(1, 2),
        complexNumber(-5, 10));

    checkCase("Mul: i * i",
        complexNumber(0, 1) * complexNumber(0, 1),
        complexNumber(-1, 0));

    // 4. Division
    checkCase("Div: (3+4i) / (1-2i)",
        complexNumber(3, 4) / complexNumber(1, -2),
        complexNumber(-1, 2));

    checkCase("Div: i / i",
        complexNumber(0, 1) / complexNumber(0, 1),
        complexNumber(1, 0));

    // 5. Power 
    checkCase("Power positive int: (1+i)^2",
        (complexNumber(1, 1) ^ 2.0f),
        complexNumber(0, 2));

    checkCase("Power positive int: i^3",
        (complexNumber(0, 1) ^ 3.0f),
        complexNumber(0, -1));

    checkCase("Power zero exponent: (3+4i)^0",
        (complexNumber(3, 4) ^ 0.0f),
        complexNumber(1, 0));

    checkCase("Power negative int: i^-1",
        (complexNumber(0, 1) ^ -1.0f),
        complexNumber(0, -1));

    checkCase("Power zero base: 0^3",
        (complexNumber(0, 0) ^ 3.0f),
        complexNumber(0, 0));

    checkCase("Power zero base zero exp: 0^0",
        (complexNumber(0, 0) ^ 0.0f),
        complexNumber(1, 0));

    checkCase("Power fractional: (-1)^0.5",
        (complexNumber(-1, 0) ^ 0.5f),
        complexNumber(0, 1));

    // 6. Root (principal root)
    checkCase("Root: sqrt(-1)",
        complexNumber(-1, 0).root(2.0f),
        complexNumber(0, 1));

    checkCase("Root: sqrt(3+4i)",
        complexNumber(3, 4).root(2.0f),
        complexNumber(2, 1));

    checkCase("Root: cbrt(8)",
        complexNumber(8, 0).root(3.0f),
        complexNumber(2, 0));

    // 7. Error Cases (exceptions)
    checkError("Error: (3+4i) / (0+0i)", 1);
    checkError("Error: 0^-2", 2);
    checkError("Error: root(0)", 3);

    cout << endl;
    cout << "Summary: " << passedCount << " / " << totalCount << " tests PASSED." << endl;

    return (passedCount == totalCount) ? 0 : 1;
}