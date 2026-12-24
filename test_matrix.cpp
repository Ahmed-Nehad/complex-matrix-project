#define MATRIX_TEST
#include "matrix.cpp"

bool reportsError(const string& input)
{
    ostringstream capturedError;
    streambuf* originalErrorBuffer = cerr.rdbuf(capturedError.rdbuf());

    matrix testedMatrix(input);

    cerr.rdbuf(originalErrorBuffer);
    return capturedError.str() == "Error\n";
}

bool runTest(const string& description, const string& input, bool expectedError)
{
    const bool passed = reportsError(input) == expectedError;
    cout << (passed ? "PASS: " : "FAIL: ") << description << endl;
    return passed;
}

bool nearlyEqual(float actual, float expected)
{
    return fabs(actual - expected) < 1e-4f;
}

bool runComplexNumberTests()
{
    const complexNumber a(3.0f, 2.0f);
    const complexNumber b(1.0f, -4.0f);
    const complexNumber sum = a + b;
    const complexNumber difference = a - b;
    const complexNumber product = a * b;
    const complexNumber quotient = a / b;
    const complexNumber square = a ^ 2.0f;
    const complexNumber squareRoot = complexNumber(3.0f, 4.0f).root(2.0f);

    bool passed = nearlyEqual(sum.getReal(), 4.0f) &&
                  nearlyEqual(sum.getImag(), -2.0f) &&
                  nearlyEqual(difference.getReal(), 2.0f) &&
                  nearlyEqual(difference.getImag(), 6.0f) &&
                  nearlyEqual(product.getReal(), 11.0f) &&
                  nearlyEqual(product.getImag(), -10.0f) &&
                  nearlyEqual(quotient.getReal(), -5.0f / 17.0f) &&
                  nearlyEqual(quotient.getImag(), 14.0f / 17.0f) &&
                  nearlyEqual(square.getReal(), 5.0f) &&
                  nearlyEqual(square.getImag(), 12.0f) &&
                  nearlyEqual(squareRoot.getReal(), 2.0f) &&
                  nearlyEqual(squareRoot.getImag(), 1.0f) &&
                  complexNumber().toString() == "0" &&
                  complexNumber(3.0f, 0.0f).toString() == "3" &&
                  complexNumber(0.0f, 1.0f).toString() == "i" &&
                  complexNumber(0.0f, -1.0f).toString() == "-i" &&
                  complexNumber(3.0f, 2.0f).toString() == "3+2i" &&
                  complexNumber(3.0f, -2.0f).toString() == "3-2i";

    bool divisionByZeroThrown = false;
    try
    {
        const complexNumber ignored = a / complexNumber();
        (void)ignored;
    }
    catch (const runtime_error&)
    {
        divisionByZeroThrown = true;
    }

    bool zeroRootDegreeThrown = false;
    try
    {
        const complexNumber ignored = a.root(0.0f);
        (void)ignored;
    }
    catch (const runtime_error&)
    {
        zeroRootDegreeThrown = true;
    }

    passed = passed && divisionByZeroThrown && zeroRootDegreeThrown;
    cout << (passed ? "PASS: " : "FAIL: ")
         << "complex-number arithmetic, powers, roots, and errors" << endl;
    return passed;
}

bool runToStringTest(const string& description, const string& input, const string& expected)
{
    matrix testedMatrix(input);
    const bool passed = testedMatrix.toString() == expected;
    cout << (passed ? "PASS: " : "FAIL: ") << description << endl;
    return passed;
}

bool runArrayConstructorTest()
{
    complexNumber inputValues[2][2] = {};
    inputValues[0][0] = complexNumber(1.0f, 0.0f);
    inputValues[0][1] = complexNumber(0.0f, 1.0f);
    inputValues[1][0] = complexNumber(-2.0f, 0.0f);
    inputValues[1][1] = complexNumber(3.0f, -1.0f);

    matrix testedMatrix(inputValues);
    const bool passed = testedMatrix.toString() == "[1 i;-2 3-i]";
    cout << (passed ? "PASS: " : "FAIL: ")
         << "constructs a matrix from a 2D complex-number array" << endl;
    return passed;
}

string makeSingleRowMatrix(int cellCount)
{
    string input = "[";
    for (int column = 0; column < cellCount; column++)
    {
        if (column > 0)
        {
            input += ' ';
        }
        input += '1';
    }
    input += ']';
    return input;
}

string makeSingleColumnMatrix(int rowCount)
{
    string input = "[";
    for (int row = 0; row < rowCount; row++)
    {
        if (row > 0)
        {
            input += ';';
        }
        input += '1';
    }
    input += ']';
    return input;
}

string makeSquareMatrix(int dimension)
{
    string input = "[";
    for (int row = 0; row < dimension; row++)
    {
        if (row > 0)
        {
            input += ';';
        }
        for (int column = 0; column < dimension; column++)
        {
            if (column > 0)
            {
                input += ' ';
            }
            input += '1';
        }
    }
    input += ']';
    return input;
}

int main()
{
    int failures = 0;

    failures += !runTest("accepts a valid matrix with complex values",
                         "[1 2.13i -i;3-4i 0 5]", false);
    failures += !runTest("accepts one cell", "[5]", false);
    failures += !runTest("accepts one row", "[1 2 3]", false);
    failures += !runTest("accepts one column", "[1;2;3]", false);
    failures += !runTest("accepts valid signed and imaginary forms",
                         "[+2 -2 +2.5 -2.5 i +i -i 7i -7i 9.3i 1+i 23-12i 3.3+3.3i 1-i]",
                         false);
    failures += !runTest("accepts a non-square matrix", "[1 2 3;4 5 6]", false);
    failures += !runTest("accepts exactly 100 columns", makeSingleRowMatrix(100), false);
    failures += !runTest("accepts exactly 100 rows", makeSingleColumnMatrix(100), false);
    failures += !runTest("accepts a 100 by 100 matrix", makeSquareMatrix(100), false);
    failures += !runTest("rejects 101 columns", makeSingleRowMatrix(101), true);
    failures += !runTest("rejects 101 rows", makeSingleColumnMatrix(101), true);

    failures += !runTest("rejects empty input", "", true);
    failures += !runTest("rejects an opening bracket without content", "[", true);
    failures += !runTest("rejects a closing bracket without content", "]", true);
    failures += !runTest("rejects missing opening bracket", "1 2]", true);
    failures += !runTest("rejects missing closing bracket", "[1 2", true);
    failures += !runTest("rejects extra opening bracket", "[[1]]", true);
    failures += !runTest("rejects an extra closing bracket", "[1]]", true);
    failures += !runTest("rejects characters after closing bracket", "[1]x", true);
    failures += !runTest("rejects an empty matrix", "[]", true);
    failures += !runTest("rejects a whitespace-only matrix", "[ ]", true);
    failures += !runTest("rejects an unsupported character in a cell", "[1 2x 3]", true);
    failures += !runTest("rejects an unsupported character in a middle row",
                         "[1 2;3@ 4;5 6]", true);
    failures += !runTest("rejects a malformed cell in a middle row",
                         "[1 2;3 1+-i;5 6]", true);
    failures += !runTest("rejects a comma separator", "[1,2]", true);
    failures += !runTest("rejects tabs between cells", "[1\t2]", true);

    failures += !runTest("rejects an empty first row", "[;1]", true);
    failures += !runTest("rejects an empty middle row", "[1;;2]", true);
    failures += !runTest("rejects an empty final row", "[1;]", true);
    failures += !runTest("rejects leading space in a row", "[ 1]", true);
    failures += !runTest("rejects trailing space in a row", "[1 ]", true);
    failures += !runTest("rejects repeated spaces between cells", "[1  2]", true);
    failures += !runTest("rejects rows with different column counts", "[1 2;3]", true);
    failures += !runTest("rejects a mismatch in a middle row", "[1 2;3 4 5;6 7]", true);

    failures += !runTest("rejects a decimal point without digits", "[.]", true);
    failures += !runTest("rejects a decimal without leading digits", "[.5]", true);
    failures += !runTest("rejects a decimal without trailing digits", "[5.]", true);
    failures += !runTest("rejects repeated decimal points", "[2.3.4]", true);
    failures += !runTest("rejects repeated imaginary units", "[ii]", true);
    failures += !runTest("rejects an imaginary unit before its coefficient", "[i2]", true);
    failures += !runTest("rejects a real value with an imaginary coefficient but no i",
                         "[1+2]", true);
    failures += !runTest("rejects malformed signs", "[1+-i]", true);
    failures += !runTest("rejects reversed imaginary signs", "[1-+i]", true);
    failures += !runTest("rejects an exponent notation not in the accepted format", "[1e3]", true);

    failures += !runToStringTest("formats real and imaginary values",
                                 "[0 i -i;1+i 2-i -2.5+3.25i]",
                                 "[0 i -i;1+i 2-i -2.5+3.25i]");
    failures += !runToStringTest("formats a real-only matrix",
                                 "[1 -2;3.5 0]",
                                 "[1 -2;3.5 0]");
    failures += !runToStringTest("formats a single zero cell", "[0]", "[0]");
    failures += !runToStringTest("formats a single row", "[1 -2 i]", "[1 -2 i]");
    failures += !runToStringTest("formats a single column", "[1;0;-2i]", "[1;0;-2i]");
    failures += !runToStringTest("formats zeros in the middle of a matrix",
                                 "[1 0 2i;0 0 0;-i 3 0]",
                                 "[1 0 2i;0 0 0;-i 3 0]");
    failures += !runArrayConstructorTest();
    failures += !runComplexNumberTests();

    cout << (failures == 0 ? "All tests passed." : "Some tests failed.") << endl;
    return failures == 0 ? 0 : 1;
}
