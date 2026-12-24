// test_subtract.cpp
// Standalone test file for matrix::subtractMatrix()
//
// How to compile and run (put this file in the same folder as matrix.cpp):
//   g++ -std=c++11 test_subtract.cpp -o test_subtract
//   ./test_subtract
//
// Note: If matrix.cpp has a different name, update the include below.

#define MATRIX_TEST
#include "matrix.cpp"

#include <exception>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

bool runSubtractTest(const string& testName,
                     const string& matrix1,
                     const string& matrix2Input,
                     const string& expected)
{
    istringstream fakeInput(matrix2Input);
    streambuf* oldCin = cin.rdbuf(fakeInput.rdbuf());
    cin.clear();

    string actual;
    try
    {
        matrix a(matrix1);
        actual = a.subtractMatrix().toString();
    }
    catch (const exception&)
    {
        actual = "ERROR";
    }

    cin.rdbuf(oldCin);
    cin.clear();

    bool passed = (actual == expected);
    cout << "[" << testName << "]" << endl;
    cout << "  Expected: " << expected << endl;
    cout << "  Actual:   " << actual << endl;
    cout << "  Result:   " << (passed ? "PASS" : "FAIL") << endl << endl;
    return passed;
}

int main()
{
    int total = 0;
    int passed = 0;

    cout << "=== Testing subtractMatrix() ===" << endl << endl;

    total++;
    if (runSubtractTest("1. Basic floats (2x3)",
                        "[5.5 3 0;-2 4.25 8]",
                        "[2.5 1 4;3 0.25 8]",
                        "[3 2 -4;-5 4 0]")) passed++;

    total++;
    if (runSubtractTest("2. Complex numbers (2x2, checks order A - B)",
                        "[5 3;2+i 4]",
                        "[2 1;1-i 6]",
                        "[3 2;1+2i -2]")) passed++;

    total++;
    if (runSubtractTest("3. Complex cancellation and pure imaginary (2x3)",
                        "[3+2i 1 -4i;0 5 -2]",
                        "[3+2i 1 2i;4 -i -2]",
                        "[0 0 -6i;-4 5+i 0]")) passed++;

    total++;
    if (runSubtractTest("4. Error: column mismatch (2x2 - 2x3)",
                        "[1 2;3 4]",
                        "[1 2 3;4 5 6]",
                        "ERROR")) passed++;

    total++;
    if (runSubtractTest("5. Error: row mismatch (2x2 - 3x2)",
                        "[1 2;3 4]",
                        "[1 2;3 4;5 6]",
                        "ERROR")) passed++;

    total++;
    if (runSubtractTest("6. Error: invalid second matrix format",
                        "[1 2;3 4]",
                        "[1 a;3 4]",
                        "ERROR")) passed++;

    total++;
    if (runSubtractTest("7. Error: missing second matrix (empty input)",
                        "[1 2;3 4]",
                        "",
                        "ERROR")) passed++;

    cout << "Summary: " << passed << " / " << total << " passed." << endl;
    return (passed == total) ? 0 : 1;
}
