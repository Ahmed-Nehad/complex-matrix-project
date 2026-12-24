#define MATRIX_TEST
#include "matrix.cpp"

bool runOperationTest(const string& firstText,
                     char operation,
                     const string& secondText,
                     const string& expected)
{
    istringstream input(secondText + '\n');
    streambuf* previousInput = cin.rdbuf(input.rdbuf());

    try
    {
        matrix first(firstText);
        const matrix result =
            operation == '*' ? first.multiplyMatrix() : first.divideMatrix();
        cin.rdbuf(previousInput);

        const bool passed = result.toString() == expected;
        cout << (passed ? "PASS: " : "FAIL: ")
             << firstText << ' ' << operation << ' ' << secondText
             << " -> " << result.toString() << endl;
        return passed;
    }
    catch (...)
    {
        cin.rdbuf(previousInput);
        throw;
    }
}

bool runErrorTest(const string& firstText, char operation, const string& secondText)
{
    istringstream input(secondText + '\n');
    streambuf* previousInput = cin.rdbuf(input.rdbuf());

    try
    {
        matrix first(firstText);
        if (operation == '*')
        {
            (void)first.multiplyMatrix();
        }
        else
        {
            (void)first.divideMatrix();
        }
        cin.rdbuf(previousInput);
    }
    catch (const runtime_error& error)
    {
        cin.rdbuf(previousInput);
        const bool passed = string(error.what()) == "ERROR";
        cout << (passed ? "PASS: " : "FAIL: ")
             << "rejects invalid " << operation << " dimensions or divisor" << endl;
        return passed;
    }
    catch (...)
    {
        cin.rdbuf(previousInput);
        throw;
    }

    cout << "FAIL: expected ERROR for invalid operation" << endl;
    return false;
}

int main()
{
    int failures = 0;

    failures += !runOperationTest("[1 2;3 4]", '*', "[5 6;7 8]", "[19 22;43 50]");
    failures += !runOperationTest("[1 2]", '*', "[3;4]", "[11]");
    failures += !runOperationTest("[i]", '*', "[i]", "[-1]");
    failures += !runOperationTest("[1+2i]", '*', "[3-i]", "[5+5i]");
    failures += !runErrorTest("[1 2]", '*', "[3 4]");

    failures += !runOperationTest("[4 6]", '/', "[2 0;0 3]", "[2 2]");
    failures += !runOperationTest("[1+i]", '/', "[1-i]", "[i]");
    failures += !runOperationTest("[2]", '/', "[i]", "[-2i]");
    failures += !runErrorTest("[1 2]", '/', "[1 2;2 4]");
    failures += !runErrorTest("[1 2 3]", '/', "[1 0;0 1]");

    cout << (failures == 0 ? "All multiplication/division tests passed."
                           : "Some multiplication/division tests failed.")
         << endl;
    return failures == 0 ? 0 : 1;
}
