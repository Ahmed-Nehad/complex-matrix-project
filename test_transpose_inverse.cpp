// Test file for matrix::transposeMatrix() and matrix::inverseMatrix().
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>

#define private public
#define MATRIX_TEST
#include "matrix.cpp"
#undef private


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

void printMatrix(const matrix& m)
{
    cout << "[";
    for (int i = 0; i < m.rows; i++)
    {
        for (int j = 0; j < m.columns; j++)
        {
            printComplex(m.values[i][j]);
            if (j < m.columns - 1) cout << " ";
        }
        if (i < m.rows - 1) cout << "; ";
    }
    cout << "]";
}

bool isClose(const complexNumber& a, const complexNumber& b, float eps = 1e-4f)
{
    return (fabs(a.getReal() - b.getReal()) < eps &&
        fabs(a.getImag() - b.getImag()) < eps);
}

bool isMatrixEqual(const matrix& a, const matrix& b, float eps = 1e-4f)
{
    if (a.rows != b.rows || a.columns != b.columns)
        return false;

    for (int i = 0; i < a.rows; i++)
    {
        for (int j = 0; j < a.columns; j++)
        {
            if (!isClose(a.values[i][j], b.values[i][j], eps))
                return false;
        }
    }
    return true;
}

matrix makeMatrix(int r, int c, const complexNumber vals[][3])
{
    matrix m;
    m.rows = r;
    m.columns = c;
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            m.values[i][j] = vals[i][j];
    return m;
}

void checkCase(const string& name, const matrix& actual, const matrix& expected)
{
    totalCount++;
    cout << "[Test " << totalCount << "] " << name << endl;
    cout << "  Expected: ";
    printMatrix(expected);
    cout << endl << "  Actual:   ";
    printMatrix(actual);
    cout << " -> ";

    if (isMatrixEqual(actual, expected))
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
        matrix res;
        if (errorCase == 1)
        {
            // Transpose with invalid dimensions (rows = 0)
            matrix m;
            m.rows = 0;
            m.columns = 2;
            res = m.transposeMatrix();
        }
        else if (errorCase == 2)
        {
            // Inverse of singular matrix [1 2; 2 4]
            complexNumber v[2][3] = {
                { complexNumber(1, 0), complexNumber(2, 0) },
                { complexNumber(2, 0), complexNumber(4, 0) }
            };
            matrix m = makeMatrix(2, 2, v);
            res = m.inverseMatrix();
        }
        else if (errorCase == 3)
        {
            // Inverse of non-square matrix [1 2 3; 4 5 6]
            complexNumber v[2][3] = {
                { complexNumber(1, 0), complexNumber(2, 0), complexNumber(3, 0) },
                { complexNumber(4, 0), complexNumber(5, 0), complexNumber(6, 0) }
            };
            matrix m = makeMatrix(2, 3, v);
            res = m.inverseMatrix();
        }
        else if (errorCase == 4)
        {
            // Inverse with invalid dimensions (rows = 0)
            matrix m;
            m.rows = 0;
            m.columns = 0;
            res = m.inverseMatrix();
        }

        cout << "no error (returned ";
        printMatrix(res);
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
    cout << "=== Testing transposeMatrix() and inverseMatrix() ===" << endl << endl;

    // --- 1. Transpose Tests ---
    {
        complexNumber inVals[2][3] = {
            { complexNumber(1, 0), complexNumber(2, 0) },
            { complexNumber(3, 0), complexNumber(4, 0) }
        };
        complexNumber expVals[2][3] = {
            { complexNumber(1, 0), complexNumber(3, 0) },
            { complexNumber(2, 0), complexNumber(4, 0) }
        };
        checkCase("Transpose square matrix [1 2; 3 4]",
            makeMatrix(2, 2, inVals).transposeMatrix(),
            makeMatrix(2, 2, expVals));
    }

    {
        complexNumber inVals[2][3] = {
            { complexNumber(1, 0), complexNumber(2, 0), complexNumber(3, 0) },
            { complexNumber(4, 0), complexNumber(5, 0), complexNumber(6, 0) }
        };
        complexNumber expVals[3][3] = {
            { complexNumber(1, 0), complexNumber(4, 0) },
            { complexNumber(2, 0), complexNumber(5, 0) },
            { complexNumber(3, 0), complexNumber(6, 0) }
        };
        checkCase("Transpose non-square matrix 2x3 -> 3x2",
            makeMatrix(2, 3, inVals).transposeMatrix(),
            makeMatrix(3, 2, expVals));
    }

    {
        complexNumber inVals[2][3] = {
            { complexNumber(1, 2), complexNumber(3, -1) },
            { complexNumber(0, 4), complexNumber(5, 0) }
        };
        complexNumber expVals[2][3] = {
            { complexNumber(1, 2), complexNumber(0, 4) },
            { complexNumber(3, -1), complexNumber(5, 0) }
        };
        checkCase("Transpose complex matrix",
            makeMatrix(2, 2, inVals).transposeMatrix(),
            makeMatrix(2, 2, expVals));
    }

    // --- 2. Inverse Tests ---
    {
        complexNumber inVals[2][3] = {
            { complexNumber(2, 0), complexNumber(1, 0) },
            { complexNumber(1, 0), complexNumber(1, 0) }
        };
        complexNumber expVals[2][3] = {
            { complexNumber(1, 0), complexNumber(-1, 0) },
            { complexNumber(-1, 0), complexNumber(2, 0) }
        };
        checkCase("Inverse standard 2x2 [2 1; 1 1]",
            makeMatrix(2, 2, inVals).inverseMatrix(),
            makeMatrix(2, 2, expVals));
    }

    {
        complexNumber inVals[2][3] = {
            { complexNumber(0, 0), complexNumber(1, 0) },
            { complexNumber(2, 0), complexNumber(4, 0) }
        };
        complexNumber expVals[2][3] = {
            { complexNumber(-2, 0), complexNumber(0.5f, 0) },
            { complexNumber(1, 0), complexNumber(0, 0) }
        };
        checkCase("Inverse with zero pivot (partial pivoting) [0 1; 2 4]",
            makeMatrix(2, 2, inVals).inverseMatrix(),
            makeMatrix(2, 2, expVals));
    }

    {
        complexNumber inVals[2][3] = {
            { complexNumber(1, 1), complexNumber(0, 0) },
            { complexNumber(0, 0), complexNumber(1, -1) }
        };
        complexNumber expVals[2][3] = {
            { complexNumber(0.5f, -0.5f), complexNumber(0, 0) },
            { complexNumber(0, 0), complexNumber(0.5f, 0.5f) }
        };
        checkCase("Inverse complex diagonal matrix",
            makeMatrix(2, 2, inVals).inverseMatrix(),
            makeMatrix(2, 2, expVals));
    }

    // --- 3. Error Cases ---
    checkError("Error: transpose with invalid rows (0x2)", 1);
    checkError("Error: inverse of singular matrix [1 2; 2 4]", 2);
    checkError("Error: inverse of non-square matrix (2x3)", 3);
    checkError("Error: inverse with invalid dimensions (0x0)", 4);

    cout << endl;
    cout << "Summary: " << passedCount << " / " << totalCount << " tests PASSED." << endl;

    return (passedCount == totalCount) ? 0 : 1;
}
