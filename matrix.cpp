#include <cstdlib>
#include <cmath>
#include <iostream>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

class complexNumber
{
private:
    float realPart;
    float imaginaryPart;

public:
    complexNumber(float r = 0.0f, float i = 0.0f)
    {
        realPart = r;
        imaginaryPart = i;
    }

    float getReal() const
    {
        return realPart;
    }

    float getImag() const
    {
        return imaginaryPart;
    }

    string toString() const
    {
        string result;

        if (realPart == 0 && imaginaryPart == 0)
        {
            return "0";
        }

        if (realPart != 0)
        {
            ostringstream ss;
            ss << realPart;
            result += ss.str();
        }

        if (imaginaryPart != 0)
        {
            if (realPart != 0 && imaginaryPart > 0)
            {
                result += '+';
            }

            if (imaginaryPart == 1)
            {
                result += 'i';
            }
            else if (imaginaryPart == -1)
            {
                result += "-i";
            }
            else
            {
                ostringstream ss;
                ss << imaginaryPart;
                result += ss.str() + 'i';
            }
        }

        return result;
    }

    complexNumber operator+(const complexNumber& other) const
    {
        return complexNumber(realPart + other.realPart,
                             imaginaryPart + other.imaginaryPart);
    }

    complexNumber operator-(const complexNumber& other) const
    {
        return complexNumber(realPart - other.realPart,
                             imaginaryPart - other.imaginaryPart);
    }

    complexNumber operator*(const complexNumber& other) const
    {
        return complexNumber(realPart * other.realPart - imaginaryPart * other.imaginaryPart,
                             realPart * other.imaginaryPart + imaginaryPart * other.realPart);
    }

    complexNumber operator/(const complexNumber& other) const
    {
        if (fabs(other.realPart) < 1e-6f && fabs(other.imaginaryPart) < 1e-6f)
        {
            throw runtime_error("ERROR");
        }

        float denom = other.realPart * other.realPart +
                      other.imaginaryPart * other.imaginaryPart;
        return complexNumber(
            (realPart * other.realPart + imaginaryPart * other.imaginaryPart) / denom,
            (imaginaryPart * other.realPart - realPart * other.imaginaryPart) / denom);
    }

    complexNumber operator^(float exp) const
    {
        float r = sqrt(realPart * realPart + imaginaryPart * imaginaryPart);

        if (r < 1e-6f)
        {
            if (exp == 0.0f)
            {
                return complexNumber(1.0f, 0.0f);
            }
            if (exp > 0.0f)
            {
                return complexNumber(0.0f, 0.0f);
            }
            throw runtime_error("ERROR");
        }
        if (fabs(exp - round(exp)) < 1e-6f)
        {
            int n = static_cast<int>(round(exp));
            int count = (n < 0) ? -n : n;
            complexNumber result(1.0f, 0.0f);

            for (int i = 0; i < count; i++)
            {
                result = result * (*this);
            }

            if (n < 0)
            {
                result = complexNumber(1.0f, 0.0f) / result;
            }

            return result;
        }
        float theta = atan2(imaginaryPart, realPart);
        float newR = pow(r, exp);
        float newTheta = theta * exp;
        return complexNumber(newR * cos(newTheta), newR * sin(newTheta));
    }

    complexNumber root(float n) const
    {
        if (fabs(n) < 1e-6f)
        {
            throw runtime_error("ERROR");
        }

        return (*this) ^ (1.0f / n);
    }
};

class matrix
{
private:
    bool isValidRow(const string& row) const
    {
        static const string complexNumberPattern =
            R"((?:[+-]?\d+(?:\.\d+)?(?:[+-](?:\d+(?:\.\d+)?)?i)?|[+-]?(?:\d+(?:\.\d+)?)?i))";
        static const regex invalidCharacters(R"([^0-9+.\-i;\[\] ])");
        static const regex rowPattern(complexNumberPattern + "(?: " + complexNumberPattern + ")*");

        return !regex_search(row, invalidCharacters) && regex_match(row, rowPattern);
    }

    void parseComplexCell(const string& cell, float& realPart, float& imaginaryPart) const
    {
        realPart = 0.0f;
        imaginaryPart = 0.0f;
        const size_t imaginaryUnitPosition = cell.find('i');

        if (imaginaryUnitPosition == string::npos)
        {
            realPart = static_cast<float>(atof(cell.c_str()));
        }
        else
        {
            const size_t signPosition = cell.find_first_of("+-", 1);
            if (signPosition == string::npos)
            {
                const string imaginaryText = cell.substr(0, imaginaryUnitPosition);
                if (imaginaryText.empty() || imaginaryText == "+")
                {
                    imaginaryPart = 1.0f;
                }
                else if (imaginaryText == "-")
                {
                    imaginaryPart = -1.0f;
                }
                else
                {
                    imaginaryPart = static_cast<float>(atof(imaginaryText.c_str()));
                }
            }
            else
            {
                const string realText = cell.substr(0, signPosition);
                const string imaginaryText =
                    cell.substr(signPosition, imaginaryUnitPosition - signPosition);
                realPart = static_cast<float>(atof(realText.c_str()));

                if (imaginaryText == "+" || imaginaryText == "-")
                {
                    imaginaryPart = imaginaryText == "+" ? 1.0f : -1.0f;
                }
                else
                {
                    imaginaryPart = static_cast<float>(atof(imaginaryText.c_str()));
                }
            }
        }
    }

    matrix multipliedBy(const matrix& other) const
    {
        if (columns != other.rows)
        {
            throw runtime_error("ERROR");
        }

        matrix result;
        result.rows = rows;
        result.columns = other.columns;

        for (int row = 0; row < result.rows; row++)
        {
            for (int column = 0; column < result.columns; column++)
            {
                complexNumber sum;
                for (int index = 0; index < columns; index++)
                {
                    sum = sum + values[row][index] * other.values[index][column];
                }
                result.values[row][column] = sum;
            }
        }

        return result;
    }

    int rows = 0;
    int columns = 0;
    complexNumber values[100][100];
    matrix() = default;

public:
    string toString() const
    {
        string result = "[";

        for (int row = 0; row < rows; row++)
        {
            for (int column = 0; column < columns; column++)
            {
                result += values[row][column].toString();

                if (column < columns - 1)
                {
                    result += ' ';
                }
            }

            if (row < rows - 1)
            {
                result += ';';
            }
        }

        result += ']';
        return result;
    }

    static matrix parseString(const string& input)
    {
        matrix parsedMatrix;

        if (input.size() <= 2 || input.front() != '[' || input.back() != ']')
        {
            throw runtime_error("ERROR");
        }

        const string matrixText = input.substr(1, input.size() - 2);

        size_t rowStart = 0;
        while (rowStart <= matrixText.size())
        {
            const size_t rowEnd = matrixText.find(';', rowStart);
            const string row = matrixText.substr(rowStart, rowEnd - rowStart);

            if (!parsedMatrix.isValidRow(row))
            {
                throw runtime_error("ERROR");
            }

            istringstream rowStream(row);
            string cell;
            int columnIndex = 0;
            while (rowStream >> cell)
            {
                if (parsedMatrix.rows >= 100 || columnIndex >= 100)
                {
                    throw runtime_error("ERROR");
                }

                float realPart = 0.0f;
                float imaginaryPart = 0.0f;
                parsedMatrix.parseComplexCell(cell, realPart, imaginaryPart);
                parsedMatrix.values[parsedMatrix.rows][columnIndex] =
                    complexNumber(realPart, imaginaryPart);
                ++columnIndex;
            }

            if (parsedMatrix.rows == 0)
            {
                parsedMatrix.columns = columnIndex;
            }
            else if (columnIndex != parsedMatrix.columns)
            {
                throw runtime_error("ERROR");
            }
            ++parsedMatrix.rows;

            if (rowEnd == string::npos)
            {
                break;
            }
            rowStart = rowEnd + 1;
        }

        return parsedMatrix;
    }

    matrix addMatrix()
    {
        return matrix();
    }

    matrix subtractMatrix()
    {
        return matrix();
    }

    matrix multiplyMatrix()
    {
        string secondMatrixText;
        if (!getline(cin, secondMatrixText))
        {
            throw runtime_error("ERROR");
        }

        const matrix secondMatrix = parseString(secondMatrixText);
        return multipliedBy(secondMatrix);
    }

    matrix powerMatrix()
    {
        return matrix();
    }

    matrix transposeMatrix()
    {
        return matrix();
    }

    complexNumber getComplexDeterminant() const
    {
        if (rows <= 0 || columns <= 0 || rows != columns || rows > 100)
        {
            throw runtime_error("ERROR");
        }

        int n = rows;
        static complexNumber work[100][100];
        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < n; c++)
            {
                work[r][c] = values[r][c];
            }
        }

        complexNumber det(1.0f, 0.0f);

        for (int col = 0; col < n; col++)
        {
            int pivotRow = col;
            float bestMagSq = work[col][col].getReal() * work[col][col].getReal() +
                              work[col][col].getImag() * work[col][col].getImag();

            for (int r = col + 1; r < n; r++)
            {
                float magSq = work[r][col].getReal() * work[r][col].getReal() +
                              work[r][col].getImag() * work[r][col].getImag();
                if (magSq > bestMagSq)
                {
                    bestMagSq = magSq;
                    pivotRow = r;
                }
            }

            if (bestMagSq < 1e-12f)
            {
                return complexNumber(0.0f, 0.0f);
            }

            if (pivotRow != col)
            {
                for (int c = col; c < n; c++)
                {
                    complexNumber temp = work[col][c];
                    work[col][c] = work[pivotRow][c];
                    work[pivotRow][c] = temp;
                }
                det = det * complexNumber(-1.0f, 0.0f);
            }

            complexNumber pivotVal = work[col][col];
            for (int r = col + 1; r < n; r++)
            {
                complexNumber factor = work[r][col] / pivotVal;
                for (int c = col; c < n; c++)
                {
                    work[r][c] = work[r][c] - (factor * work[col][c]);
                }
            }

            det = det * pivotVal;
        }

        return det;
    }

    matrix inverseMatrix() const
    {
        if (rows <= 0 || columns <= 0 || rows != columns)
        {
            throw runtime_error("ERROR");
        }

        complexNumber augmented[100][200];
        for (int row = 0; row < rows; row++)
        {
            for (int column = 0; column < columns; column++)
            {
                augmented[row][column] = values[row][column];
                augmented[row][column + columns] =
                    complexNumber(row == column ? 1.0f : 0.0f, 0.0f);
            }
        }

        for (int column = 0; column < columns; column++)
        {
            int pivotRow = column;
            float bestMagnitudeSquared =
                augmented[column][column].getReal() * augmented[column][column].getReal() +
                augmented[column][column].getImag() * augmented[column][column].getImag();

            for (int row = column + 1; row < rows; row++)
            {
                const float magnitudeSquared =
                    augmented[row][column].getReal() * augmented[row][column].getReal() +
                    augmented[row][column].getImag() * augmented[row][column].getImag();
                if (magnitudeSquared > bestMagnitudeSquared)
                {
                    bestMagnitudeSquared = magnitudeSquared;
                    pivotRow = row;
                }
            }

            if (bestMagnitudeSquared < 1e-12f)
            {
                throw runtime_error("ERROR");
            }

            if (pivotRow != column)
            {
                for (int index = 0; index < 2 * columns; index++)
                {
                    const complexNumber temp = augmented[column][index];
                    augmented[column][index] = augmented[pivotRow][index];
                    augmented[pivotRow][index] = temp;
                }
            }

            const complexNumber pivot = augmented[column][column];
            for (int index = 0; index < 2 * columns; index++)
            {
                augmented[column][index] = augmented[column][index] / pivot;
            }

            for (int row = 0; row < rows; row++)
            {
                if (row == column)
                {
                    continue;
                }

                const complexNumber factor = augmented[row][column];
                for (int index = 0; index < 2 * columns; index++)
                {
                    augmented[row][index] =
                        augmented[row][index] - factor * augmented[column][index];
                }
            }
        }

        matrix result;
        result.rows = rows;
        result.columns = columns;
        for (int row = 0; row < rows; row++)
        {
            for (int column = 0; column < columns; column++)
            {
                result.values[row][column] = augmented[row][column + columns];
            }
        }
        return result;
    }

    matrix divideMatrix()
    {
        string secondMatrixText;
        if (!getline(cin, secondMatrixText))
        {
            throw runtime_error("ERROR");
        }

        const matrix secondMatrix = parseString(secondMatrixText);
        return multipliedBy(secondMatrix.inverseMatrix());
    }

    // Receives a string such as "[10 2.13 3;-5 0 4;16.5 1 8]" for the complex-number 2D array.
    matrix(const string& input) : matrix(parseString(input))
    {
    }

    template <size_t rowCount, size_t columnCount>
    matrix(const complexNumber (&inputValues)[rowCount][columnCount])
    {
        if (rowCount > 100 || columnCount > 100)
        {
            throw runtime_error("ERROR");
        }

        rows = static_cast<int>(rowCount);
        columns = static_cast<int>(columnCount);

        for (int row = 0; row < rows; row++)
        {
            for (int column = 0; column < columns; column++)
            {
                values[row][column] = inputValues[row][column];
            }
        }
    }
};

#ifndef MATRIX_TEST
int main()
{
    try
    {
        string input;
        getline(cin, input);
        matrix inputMatrix(input);

        string operation;
        if (!getline(cin, operation) || operation.empty())
        {
            throw runtime_error("ERROR");
        }

        if (operation.size() > 1)
        {
            throw runtime_error("ERROR");
        }

        switch (operation[0])
        {
        case '+':
            cout << inputMatrix.addMatrix().toString() << endl;
            break;
        case '-':
            cout << inputMatrix.subtractMatrix().toString() << endl;
            break;
        case '*':
            cout << inputMatrix.multiplyMatrix().toString() << endl;
            break;
        case '^':
            cout << inputMatrix.powerMatrix().toString() << endl;
            break;
        case 'T':
        case 't':
            cout << inputMatrix.transposeMatrix().toString() << endl;
            break;
        case 'D':
        case 'd':
            cout << inputMatrix.getComplexDeterminant().toString() << endl;
            break;
        case 'I':
        case 'i':
            cout << inputMatrix.inverseMatrix().toString() << endl;
            break;
        case '/':
            cout << inputMatrix.divideMatrix().toString() << endl;
            break;
        default:
            throw runtime_error("ERROR");
        }

        return 0;
    }
    catch (const exception&)
    {
        cerr << "ERROR" << endl;
        return 1;
    }
}
#endif
