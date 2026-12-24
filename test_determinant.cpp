#define MATRIX_TEST
#include "matrix.cpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

static bool approxEqual(float a, float b, float eps = 1e-3f)
{
    return std::fabs(a - b) < eps;
}

int main()
{
    // 1. Real 2x2 matrix requiring a row swap; determinant is 15.2.
    matrix m1("[1 -2.5;4 5.2]");
    complexNumber d1 = m1.getComplexDeterminant();
    assert(approxEqual(d1.getReal(), 15.2f));
    assert(approxEqual(d1.getImag(), 0.0f));

    // 2. Complex 2x2 matrix; determinant is (1+i)(3-i) = 4+2i.
    matrix m2("[1+i 2;0 3-i]");
    complexNumber d2 = m2.getComplexDeterminant();
    assert(approxEqual(d2.getReal(), 4.0f));
    assert(approxEqual(d2.getImag(), 2.0f));

    // 3. Singular matrix has determinant zero.
    matrix m3("[1 2;2 4]");
    complexNumber d3 = m3.getComplexDeterminant();
    assert(approxEqual(d3.getReal(), 0.0f));
    assert(approxEqual(d3.getImag(), 0.0f));

    // 4. Non-square matrices are rejected.
    matrix m4("[1 -2.5 10;4 5.2 12]");
    bool threwError = false;
    try
    {
        (void)m4.getComplexDeterminant();
    }
    catch (const std::runtime_error& error)
    {
        threwError = std::string(error.what()) == "ERROR";
    }
    assert(threwError);

    std::cout << "PASS: determinant tests" << std::endl;
    return 0;
}
