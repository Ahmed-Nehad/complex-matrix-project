// test_add.cpp
// Standalone test file for matrix::addMatrix()
//
// How to compile and run (put this file in the same folder as matrix.cpp):
//   g++ -std=c++11 test_add.cpp -o test_add
//   ./test_add
//
// Note: If matrix.cpp has a different name, update the include below.

#define MATRIX_TEST
#include "matrix.cpp"

#include <exception>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

bool runAddTest(const string& testName,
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
        actual = a.addMatrix().toString();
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

    cout << "=== Testing addMatrix() ===" << endl << endl;

    total++;
    if (runAddTest("1. Project Example 1 (3x3 floats)",
                   "[1 -2.5 3;4 5.25 6;7 8 9.12]",
                   "[3 4.2 10.2;12 -1 0;67 2 13]",
                   "[4 1.7 13.2;16 4.25 6;74 10 22.12]")) passed++;

    total++;
    if (runAddTest("2. Complex numbers (2x2)",
                   "[1+2i 3;-i 4]",
                   "[2-i 5;3i -1]",
                   "[3+i 8;2i 3]")) passed++;

    total++;
    if (runAddTest("3. Rectangular (2x3) with zeros",
                   "[5 -2 3i;0 1-i 4]",
                   "[-5 2 -3i;7 1+i -4]",
                   "[0 0 0;7 2 0]")) passed++;

    total++;
    if (runAddTest("4. Error: column mismatch (2x2 + 2x3)",
                   "[1 2;3 4]",
                   "[1 2 3;4 5 6]",
                   "ERROR")) passed++;

    total++;
    if (runAddTest("5. Error: row mismatch (2x2 + 3x2)",
                   "[1 2;3 4]",
                   "[1 2;3 4;5 6]",
                   "ERROR")) passed++;

    total++;
    if (runAddTest("6. Error: invalid second matrix format",
                   "[1 2;3 4]",
                   "[1 2;3]",
                   "ERROR")) passed++;

    total++;
    if (runAddTest("7. Error: missing second matrix (empty input)",
                   "[1 2;3 4]",
                   "",
                   "ERROR")) passed++;

    cout << "Summary: " << passed << " / " << total << " passed." << endl;
    return (passed == total) ? 0 : 1;
}
