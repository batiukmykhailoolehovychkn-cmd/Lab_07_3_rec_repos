#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;

void CreateRow(int** a, int rowNo, int colCount, int Low, int High, int colNo);
void CreateRows(int** a, int rowCount, int colCount, int Low, int High, int rowNo);
void InputRow(int** a, int rowNo, int colCount, int colNo);
void InputRows(int** a, int rowCount, int colCount, int rowNo);
void PrintRow(int** a, int rowNo, int colCount, int colNo);
void PrintRows(int** a, int rowCount, int colCount, int rowNo);

void Part1_NegOddCol(int** a, int rowCount, int colNo, int rowNo, int& k_neg);
int  Part1_CharCol(int** a, int rowCount, int colNo);
void Part1_SwapCols(int** a, int rowCount, int col1, int col2, int rowNo);
void Part1_BubblePass(int** a, int rowCount, int colCount, int j, int& swapped);
void Part1_SortCols(int** a, int rowCount, int colCount, int pass);

void Part2_HasNeg(int** a, int rowCount, int colNo, int rowNo, bool& found);
void Part2_SumCol(int** a, int rowCount, int colNo, int rowNo, int& sum);
int  Part2_SumNegCols(int** a, int rowCount, int colCount, int colNo);

void CreateRow(int** a, int rowNo, int colCount, int Low, int High, int colNo)
{
    a[rowNo][colNo] = Low + rand() % (High - Low + 1);
    if (colNo < colCount - 1)
        CreateRow(a, rowNo, colCount, Low, High, colNo + 1);
}

void CreateRows(int** a, int rowCount, int colCount, int Low, int High, int rowNo)
{
    CreateRow(a, rowNo, colCount, Low, High, 0);
    if (rowNo < rowCount - 1)
        CreateRows(a, rowCount, colCount, Low, High, rowNo + 1);
}

void InputRow(int** a, int rowNo, int colCount, int colNo)
{
    cout << "a[" << rowNo << "][" << colNo << "] = ";
    cin >> a[rowNo][colNo];
    if (colNo < colCount - 1)
        InputRow(a, rowNo, colCount, colNo + 1);
    else
        cout << endl;
}

void InputRows(int** a, int rowCount, int colCount, int rowNo)
{
    InputRow(a, rowNo, colCount, 0);
    if (rowNo < rowCount - 1)
        InputRows(a, rowCount, colCount, rowNo + 1);
    else
        cout << endl;
}

void PrintRow(int** a, int rowNo, int colCount, int colNo)
{
    cout << setw(6) << a[rowNo][colNo];
    if (colNo < colCount - 1)
        PrintRow(a, rowNo, colCount, colNo + 1);
    else
        cout << endl;
}

void PrintRows(int** a, int rowCount, int colCount, int rowNo)
{
    PrintRow(a, rowNo, colCount, 0);
    if (rowNo < rowCount - 1)
        PrintRows(a, rowCount, colCount, rowNo + 1);
    else
        cout << endl;
}


// п≥драхунок суми модул≥в в≥д'Їмних непарних елемент≥в стовпц€
void Part1_NegOddCol(int** a, int rowCount, int colNo, int rowNo, int& k_neg)
{
    if (a[rowNo][colNo] < 0 && a[rowNo][colNo] % 2 != 0)
        k_neg += -a[rowNo][colNo];
    if (rowNo < rowCount - 1)
        Part1_NegOddCol(a, rowCount, colNo, rowNo + 1, k_neg);
}

// обчисленн€ характеристики стовпц€ colNo
int Part1_CharCol(int** a, int rowCount, int colNo)
{
    int k = 0;
    Part1_NegOddCol(a, rowCount, colNo, 0, k);
    return k;
}

// обм≥н двох стовпц≥в 
void Part1_SwapCols(int** a, int rowCount, int col1, int col2, int rowNo)
{
    int tmp = a[rowNo][col1];
    a[rowNo][col1] = a[rowNo][col2];
    a[rowNo][col2] = tmp;
    if (rowNo < rowCount - 1)
        Part1_SwapCols(a, rowCount, col1, col2, rowNo + 1);
}

// один прох≥д бульбашкового сортуванн€
void Part1_BubblePass(int** a, int rowCount, int colCount, int j, int& swapped)
{
    if (Part1_CharCol(a, rowCount, j) > Part1_CharCol(a, rowCount, j + 1))
    {
        Part1_SwapCols(a, rowCount, j, j + 1, 0);
        swapped = 1;
    }
    if (j < colCount - 2)
        Part1_BubblePass(a, rowCount, colCount, j + 1, swapped);
}

// сортуванн€ стовпц≥в за характеристикою
void Part1_SortCols(int** a, int rowCount, int colCount, int pass)
{
    int swapped = 0;
    Part1_BubblePass(a, rowCount, colCount, 0, swapped);
    if (swapped && pass < colCount - 1)
        Part1_SortCols(a, rowCount, colCount, pass + 1);
}


// перев≥рка на€вност≥ в≥д'Їмного елемента у стовпц≥
void Part2_HasNeg(int** a, int rowCount, int colNo, int rowNo, bool& found)
{
    if (a[rowNo][colNo] < 0)
        found = true;
    if (!found && rowNo < rowCount - 1)
        Part2_HasNeg(a, rowCount, colNo, rowNo + 1, found);
}

// обчисленн€ суми елемент≥в стовпц€
void Part2_SumCol(int** a, int rowCount, int colNo, int rowNo, int& sum)
{
    sum += a[rowNo][colNo];
    if (rowNo < rowCount - 1)
        Part2_SumCol(a, rowCount, colNo, rowNo + 1, sum);
}

// сума елемент≥в стовпц≥в з в≥д'Їмними елементами
int Part2_SumNegCols(int** a, int rowCount, int colCount, int colNo)
{
    bool found = false;
    Part2_HasNeg(a, rowCount, colNo, 0, found);

    int colSum = 0;
    if (found)
        Part2_SumCol(a, rowCount, colNo, 0, colSum);

    if (colNo < colCount - 1)
        colSum += Part2_SumNegCols(a, rowCount, colCount, colNo + 1);

    return colSum;
}

int main()
{
    srand((unsigned)time(NULL));

    int Low = -9;
    int High = 9;

    int rowCount, colCount;
    cout << "rowCount = "; cin >> rowCount;
    cout << "colCount = "; cin >> colCount;

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    CreateRows(a, rowCount, colCount, Low, High, 0);
    //InputRows(a, rowCount, colCount, 0);

    cout << "\nInitial matrix:" << endl;
    PrintRows(a, rowCount, colCount, 0);

    Part1_SortCols(a, rowCount, colCount, 0);
    cout << "Matrix after sorting columns by characteristic (ascending):" << endl;
    PrintRows(a, rowCount, colCount, 0);

    int result = Part2_SumNegCols(a, rowCount, colCount, 0);
    cout << "Sum of elements in columns with at least one negative: "
        << result << endl;

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}