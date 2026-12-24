// test_power.cpp
// Standalone test file for matrix::powerMatrix()
//
// How to compile and run (put this file in the same folder as matrix.cpp):
//   g++ -std=c++11 test_power.cpp -o test_power
//   ./test_power
//
// Note: If matrix.cpp has a different name, update the include below.

#define MATRIX_TEST
#include "matrix.cpp"

#include <exception>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

bool runPowerTest(const string& testName,
                  const string& matrixInput,
                  const string& powerInput,
                  const string& expected)
{
    istringstream fakeInput(powerInput);
    streambuf* oldCin = cin.rdbuf(fakeInput.rdbuf());
    cin.clear();

    string actual;
    try
    {
        matrix a(matrixInput);
        actual = a.powerMatrix().toString();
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

    cout << "=== Testing powerMatrix() ===" << endl << endl;

    total++;
    if (runPowerTest("1. Project Example 2 (2x2 float, power 2)",
                     "[1 -2.5;4 5.2]",
                     "2",
                     "[-9 -15.5;24.8 17.04]")) passed++;

    total++;
    if (runPowerTest("2. Power 1 (returns same matrix)",
                     "[1 -2.5;4 5.2]",
                     "1",
                     "[1 -2.5;4 5.2]")) passed++;

    total++;
    if (runPowerTest("3. Power 3 (2x2 integers)",
                     "[1 2;3 4]",
                     "3",
                     "[37 54;81 118]")) passed++;

    total++;
    if (runPowerTest("4. Power 3 (2x2 floats from Example 2)",
                     "[1 -2.5;4 5.2]",
                     "3",
                     "[-71 -58.1;92.96 26.608]")) passed++;

    total++;
    if (runPowerTest("5. Complex square matrix (power 2)",
                     "[1+i 0;2 i]",
                     "2",
                     "[2i 0;2+4i -1]")) passed++;

    total++;
    if (runPowerTest("6. Leading zero positive integer (02)",
                     "[1 2;3 4]",
                     "02",
                     "[7 10;15 22]")) passed++;

    total++;
    if (runPowerTest("7. Error: non-square matrix (2x3)",
                     "[1 2 3;4 5 6]",
                     "2",
                     "ERROR")) passed++;

    total++;
    if (runPowerTest("8. Error: power is 0",
                     "[1 2;3 4]",
                     "0",
                     "ERROR")) passed++;

    total++;
    if (runPowerTest("9. Error: negative power (-2)",
                     "[1 2;3 4]",
                     "-2",
                     "ERROR")) passed++;

    total++;
    if (runPowerTest("10. Error: decimal power (2.5)",
                     "[1 2;3 4]",
                     "2.5",
                     "ERROR")) passed++;

    total++;
    if (runPowerTest("11. Error: letters in power (abc)",
                     "[1 2;3 4]",
                     "abc",
                     "ERROR")) passed++;

    total++;
    if (runPowerTest("12. Error: space in power (2 3)",
                     "[1 2;3 4]",
                     "2 3",
                     "ERROR")) passed++;

    total++;
    if (runPowerTest("13. Error: empty power line",
                     "[1 2;3 4]",
                     "",
                     "ERROR")) passed++;

    total++;
    if (runPowerTest("14. Error: integer overflow (99999999999999)",
                     "[1 2;3 4]",
                     "99999999999999",
                     "ERROR")) passed++;

    cout << "Summary: " << passed << " / " << total << " passed." << endl;
    return (passed == total) ? 0 : 1;
}
