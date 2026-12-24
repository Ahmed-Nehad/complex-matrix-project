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
        string secondMatrix;
        if (!getline(cin, secondMatrix))
        {
            throw runtime_error("ERROR");
        }

        matrix inputMatrix2 = parseString(secondMatrix);

        if (rows != inputMatrix2.rows || columns != inputMatrix2.columns)
        {
            throw runtime_error("ERROR");
        }

        matrix result;
        result.rows = rows;
        result.columns = columns;

        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < columns; j++)
            {
                result.values[i][j] = values[i][j] + inputMatrix2.values[i][j];
            }
        }

        return result;
    }

    matrix subtractMatrix()
    {
        string secondMatrix;
        if (!getline(cin, secondMatrix))
        {
            throw runtime_error("ERROR");
        }

        matrix inputMatrix2 = parseString(secondMatrix);

        if (rows != inputMatrix2.rows || columns != inputMatrix2.columns)
        {
            throw runtime_error("ERROR");
        }

        matrix result;
        result.rows = rows;
        result.columns = columns;

        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < columns; j++)
            {
                result.values[i][j] = values[i][j] - inputMatrix2.values[i][j];
            }
        }

        return result;
    }

    matrix multiplyMatrix()
    {
        string secondMatrix;
        if (!getline(cin, secondMatrix))
        {
            throw runtime_error("ERROR");
        }
        matrix inputMatrix2 = parseString(secondMatrix);

        if (columns != inputMatrix2.rows)
        {
            throw runtime_error("ERROR");
        }

        matrix result;
        result.rows = rows;
        result.columns = inputMatrix2.columns;
        for (int i = 0; i < result.rows; i++)
        {
            for (int j = 0; j < result.columns; j++)
            {
                complexNumber sum = 0;
                for (int k = 0; k < inputMatrix2.rows; k++)
                {
                    sum = sum + (values[i][k] * inputMatrix2.values[k][j]);
                }
                result.values[i][j] = sum;
            }
        }
        return result;
    }

    matrix powerMatrix()
    {
        if (rows <= 0 || columns <= 0 || rows != columns)
        {
            throw runtime_error("ERROR");
        }

        string powerStr;
        if (!getline(cin, powerStr) || powerStr.empty())
        {
            throw runtime_error("ERROR");
        }

        for (size_t i = 0; i < powerStr.size(); i++)
        {
            if (powerStr[i] < '0' || powerStr[i] > '9')
            {
                throw runtime_error("ERROR");
            }
        }

        int x = stoi(powerStr);
        if (x <= 0)
        {
            throw runtime_error("ERROR");
        }

        matrix result;
        result.rows = rows;
        result.columns = columns;
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < columns; j++)
            {
                result.values[i][j] = values[i][j];
            }
        }

        for (int p = 2; p <= x; p++)
        {
            matrix next;
            next.rows = rows;
            next.columns = columns;

            for (int i = 0; i < rows; i++)
            {
                for (int j = 0; j < columns; j++)
                {
                    complexNumber sum = 0;
                    for (int k = 0; k < columns; k++)
                    {
                        sum = sum + (result.values[i][k] * values[k][j]);
                    }
                    next.values[i][j] = sum;
                }
            }

            result = next;
        }

        return result;
    }

    matrix transposeMatrix()
    {
		if (rows <= 0 || columns <= 0 || rows > 100 || columns > 100) {
			throw runtime_error("ERROR");
		}
        matrix transposedMatrix;
		transposedMatrix.rows = columns;
		transposedMatrix.columns = rows;
        for (int i = 0; i < transposedMatrix.rows; i++)
		{
			for (int j = 0; j < transposedMatrix.columns; j++)
			{
				transposedMatrix.values[i][j] = values[j][i];
			}
		}
        return transposedMatrix;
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

    matrix inverseMatrix()
    {
        if (rows <= 0 || columns <= 0 || rows != columns || rows > 100)
        {
            throw runtime_error("ERROR");
        }
		static complexNumber temp[100][100];
		matrix invertedMatrix;
        invertedMatrix.rows = rows;
        invertedMatrix.columns = rows;
        for (int i = 0; i < invertedMatrix.rows; i++)
        {
            for (int j = 0; j < invertedMatrix.columns; j++)
            {
                temp[i][j] = values[i][j];
                if (i==j)
					invertedMatrix.values[i][j] = complexNumber(1.0f, 0.0f);
                else 
                    invertedMatrix.values[i][j] = complexNumber(0.0f, 0.0f);
            }
        }
        for (int column = 0; column < invertedMatrix.columns; column++)
        {
            int pivotRow = column;
            float bestMagSq = temp[column][column].getReal() * temp[column][column].getReal() + temp[column][column].getImag() * temp[column][column].getImag();

            for (int r = column + 1; r < rows; r++)
            {
                float magSq = temp[r][column].getReal() * temp[r][column].getReal() + temp[r][column].getImag() * temp[r][column].getImag();
                if (magSq > bestMagSq)
                {
                    bestMagSq = magSq;
                    pivotRow = r;
                }
            }
            if (bestMagSq < 1e-12f)
            {
                throw runtime_error("ERROR");
            }
            if (pivotRow != column)
            {
                for (int c = 0; c < rows; c++)
                {
                    complexNumber t1 = temp[column][c];
                    temp[column][c] = temp[pivotRow][c];
                    temp[pivotRow][c] = t1;

                    complexNumber t2 = invertedMatrix.values[column][c];
                    invertedMatrix.values[column][c] = invertedMatrix.values[pivotRow][c];
                    invertedMatrix.values[pivotRow][c] = t2;
                }
            }

            complexNumber pivot = temp[column][column];
            for (int i = 0; i < rows; i++)
            {
				temp[column][i] = temp[column][i] / pivot;
				invertedMatrix.values[column][i] = invertedMatrix.values[column][i] / pivot;
			}
            for (int row = 0; row < rows; row++)
            {
                if (row == column)
                    continue;

                complexNumber factor = temp[row][column];

                for (int c = 0; c < rows; c++)
                {
                    temp[row][c] = temp[row][c] - (factor * temp[column][c]);
                    invertedMatrix.values[row][c] = invertedMatrix.values[row][c] - (factor * invertedMatrix.values[column][c]);
                }
            }
        }
        return invertedMatrix;
    }

    matrix divideMatrix()
    {
        string secondMatrix;
        if (!getline(cin, secondMatrix))
        {
            throw runtime_error("ERROR");
        }
        matrix inputMatrix2 = parseString(secondMatrix);

        if (inputMatrix2.rows != inputMatrix2.columns)
        {
            throw runtime_error("ERROR");
        }
        if (columns != inputMatrix2.rows)
        {
            throw runtime_error("ERROR");
        }

        complexNumber determinant = inputMatrix2.getComplexDeterminant();
        if (determinant.getReal() == 0.0f && determinant.getImag() == 0.0f)
        {
            throw runtime_error("ERROR");
        }

        matrix invertedMatrix = inputMatrix2.inverseMatrix();
        matrix result;
        result.rows = rows;
        result.columns = invertedMatrix.columns;
        for (int i = 0; i < result.rows; i++)
        {
            for (int j = 0; j < result.columns; j++)
            {
                complexNumber sum = 0;
                for (int k = 0; k < invertedMatrix.rows; k++)
                {
                    sum = sum + (values[i][k] * invertedMatrix.values[k][j]);
                }
                result.values[i][j] = sum;
            }
        }
        return result;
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
