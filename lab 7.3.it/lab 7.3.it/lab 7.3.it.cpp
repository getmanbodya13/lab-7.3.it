#include <iostream>
#include <iomanip>
#include <ctime>

using namespace std;

void CreateMatrix(int** a, int rows, int cols, int Low, int High);
void PrintMatrix(int** a, int rows, int cols);
void CondenseMatrix(int**& a, int& rows, int& cols);
int FindFirstRowWithPositive(int** a, int rows, int cols);

int main()
{
    srand((unsigned)time(NULL));
    int rows, cols;

    cout << "Rows = ";
    cin >> rows;
    cout << "Cols = ";
    cin >> cols;

    int** A = new int* [rows];
    for (int i = 0; i < rows; i++)
        A[i] = new int[cols];

    CreateMatrix(A, rows, cols, -2, 2);

    cout << "\nInitial Matrix:\n";
    PrintMatrix(A, rows, cols);

    int firstPositiveRow = FindFirstRowWithPositive(A, rows, cols);
    if (firstPositiveRow != -1)
        cout << "\nFirst row with a positive element: " << firstPositiveRow << endl;
    else
        cout << "\nNo rows with positive elements found." << endl;

    CondenseMatrix(A, rows, cols);

    cout << "\nCondensed Matrix:\n";
    PrintMatrix(A, rows, cols);

    for (int i = 0; i < rows; i++)
        delete[] A[i];
    delete[] A;

    return 0;
}

void CreateMatrix(int** a, int rows, int cols, int Low, int High)
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}

void PrintMatrix(int** a, int rows, int cols)
{
    if (rows == 0 || cols == 0) {
        cout << "Matrix is empty." << endl;
        return;
    }
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            cout << setw(4) << a[i][j];
        cout << endl;
    }
}

void CondenseMatrix(int**& a, int& rows, int& cols)
{
    bool* keepRow = new bool[rows];
    int newRows = 0;
    for (int i = 0; i < rows; i++) {
        bool allZero = true;
        for (int j = 0; j < cols; j++) {
            if (a[i][j] != 0) {
                allZero = false;
                break;
            }
        }
        keepRow[i] = !allZero;
        if (!allZero) newRows++;
    }

    bool* keepCol = new bool[cols];
    int newCols = 0;
    for (int j = 0; j < cols; j++) {
        bool allZero = true;
        for (int i = 0; i < rows; i++) {
            if (a[i][j] != 0) {
                allZero = false;
                break;
            }
        }
        keepCol[j] = !allZero;
        if (!allZero) newCols++;
    }
    if (newRows == rows && newCols == cols) {
        delete[] keepRow;
        delete[] keepCol;
        return;
    }

    int** newA = nullptr;
    if (newRows > 0 && newCols > 0) {
        newA = new int* [newRows];
        for (int i = 0; i < newRows; i++) {
            newA[i] = new int[newCols];
        }

        int newI = 0;
        for (int i = 0; i < rows; i++) {
            if (keepRow[i]) {
                int newJ = 0;
                for (int j = 0; j < cols; j++) {
                    if (keepCol[j]) {
                        newA[newI][newJ] = a[i][j];
                        newJ++;
                    }
                }
                newI++;
            }
        }
    }

    for (int i = 0; i < rows; i++) {
        delete[] a[i];
    }
    delete[] a;

    a = newA;
    rows = newRows;
    cols = newCols;

    delete[] keepRow;
    delete[] keepCol;
}

int FindFirstRowWithPositive(int** a, int rows, int cols)
{
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (a[i][j] > 0) {
                return i;
            }
        }
    }
    return -1;
}