#include <iostream>
#include <iomanip>
#include <ctime>
#include <cstdlib>

using namespace std;

void CreateRow(int** a, const int i, const int colCount, const int Low, const int High, int j);
void CreateRows(int** a, const int rowCount, const int colCount, const int Low, const int High, int i);
void PrintRow(int** a, const int i, const int colCount, int j);
void PrintRows(int** a, const int rowCount, const int colCount, int i);
void BubblePass(int** a, const int rowCount, const int colCount, const int i0, int i1);
void Sort(int** a, const int rowCount, const int colCount, int i0);
void Change(int** a, const int row1, const int row2, const int colCount);
void CalcRow(int** a, const int i, const int colCount, int& S, int& k, int j);
void Calc(int** a, const int rowCount, const int colCount, int& S, int& k, int i);

int main()
{
    srand((unsigned)time(NULL));

    const int Low = -12;
    const int High = 23;
    const int rowCount = 7;
    const int colCount = 6;

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    CreateRows(a, rowCount, colCount, Low, High, 0);

    cout << "--------------------------------\n";
    cout << "Original Matrix:\n";
    cout << endl;
    PrintRows(a, rowCount, colCount, 0);

    Sort(a, rowCount, colCount, 0);

    cout << "--------------------------------\n";
    cout << "Sorted Matrix (Task 2):\n";
    cout << endl;
    PrintRows(a, rowCount, colCount, 0);

    int S = 0;
    int k = 0;
    Calc(a, rowCount, colCount, S, k, 0);

    cout << "--------------------------------\n";
    cout << "Task 1 Results:\n";
    cout << "Sum (S) = " << S << endl;
    cout << "Count (k) = " << k << endl;

    cout << "\nModified Matrix (Task 1):\n";
    cout << endl;
    PrintRows(a, rowCount, colCount, 0);

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

void CreateRow(int** a, const int i, const int colCount, const int Low, const int High, int j)
{
    if (j == colCount)
        return;

    a[i][j] = Low + rand() % (High - Low + 1);

    CreateRow(a, i, colCount, Low, High, j + 1);
}

void CreateRows(int** a, const int rowCount, const int colCount, const int Low, const int High, int i)
{
    if (i == rowCount)
        return;

    CreateRow(a, i, colCount, Low, High, 0);

    CreateRows(a, rowCount, colCount, Low, High, i + 1);
}

void PrintRow(int** a, const int i, const int colCount, int j)
{
    if (j == colCount)
    {
        cout << endl;
        return;
    }

    cout << setw(5) << a[i][j];

    PrintRow(a, i, colCount, j + 1);
}

void PrintRows(int** a, const int rowCount, const int colCount, int i)
{
    if (i == rowCount)
    {
        cout << endl;
        return;
    }

    PrintRow(a, i, colCount, 0);

    PrintRows(a, rowCount, colCount, i + 1);
}

void Change(int** a, const int row1, const int row2, const int colCount)
{
    int tmp;
    for (int j = 0; j < colCount; j++)
    {
        tmp = a[row1][j];
        a[row1][j] = a[row2][j];
        a[row2][j] = tmp;
    }
}

void BubblePass(int** a, const int rowCount, const int colCount, const int i0, int i1)
{
    if (i1 == rowCount - i0 - 1)
        return;

    if ((a[i1][0] > a[i1 + 1][0])
        ||
        (a[i1][0] == a[i1 + 1][0] && a[i1][1] > a[i1 + 1][1])
        ||
        (a[i1][0] == a[i1 + 1][0] && a[i1][1] == a[i1 + 1][1] && a[i1][3] < a[i1 + 1][3]))
    {
        Change(a, i1, i1 + 1, colCount);
    }

    BubblePass(a, rowCount, colCount, i0, i1 + 1);
}

void Sort(int** a, const int rowCount, const int colCount, int i0)
{
    if (i0 == rowCount - 1)
        return;

    BubblePass(a, rowCount, colCount, i0, 0);

    Sort(a, rowCount, colCount, i0 + 1);
}

void CalcRow(int** a, const int i, const int colCount, int& S, int& k, int j)
{
    if (j == colCount)
        return;

    if ((a[i][j] % 2 != 0) || (a[i][j] >= 0))
    {
        S += a[i][j];
        k++;
        a[i][j] = 0;
    }

    CalcRow(a, i, colCount, S, k, j + 1);
}

void Calc(int** a, const int rowCount, const int colCount, int& S, int& k, int i)
{
    if (i == rowCount)
        return;

    CalcRow(a, i, colCount, S, k, 0);

    Calc(a, rowCount, colCount, S, k, i + 1);
}