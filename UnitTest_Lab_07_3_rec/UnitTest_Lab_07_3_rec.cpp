#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_07_3_rec/Lab_07_3_rec.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab073rec
{
    TEST_CLASS(UnitTestLab073rec)
    {
    public:

        // Тест 1: Характеристика стовпця з двома від'ємними непарними (-3, -9)  12
        TEST_METHOD(TestPart1_CharCol_NegOdd)
        {
            int rowCount = 3;
            int** a = new int* [rowCount];
            for (int i = 0; i < rowCount; i++) a[i] = new int[1];
            a[0][0] = -3;  // від'ємне непарне  |?3| = 3
            a[1][0] = -9;  // від'ємне непарне  |?9| = 9
            a[2][0] = 2;  // позитивне ? ігноруємо
            int result = Part1_CharCol(a, rowCount, 0);
            Assert::AreEqual(12, result);  // 3 + 9 = 12
            for (int i = 0; i < rowCount; i++) delete[] a[i];
            delete[] a;
        }

        // Тест 2: Характеристика стовпця без від'ємних непарних  0
        TEST_METHOD(TestPart1_CharCol_Zero)
        {
            int rowCount = 3;
            int** a = new int* [rowCount];
            for (int i = 0; i < rowCount; i++) a[i] = new int[1];
            a[0][0] = -2;  // від'ємне парне    ігноруємо
            a[1][0] = 5;  // позитивне непарне  ігноруємо
            a[2][0] = 0;
            int result = Part1_CharCol(a, rowCount, 0);
            Assert::AreEqual(0, result);
            for (int i = 0; i < rowCount; i++) delete[] a[i];
            delete[] a;
        }

        // Тест 3: Сортування — ch={7,1} ? після сортування ch[0]=1, ch[1]=7
        TEST_METHOD(TestPart1_SortCols)
        {
            int rowCount = 1, colCount = 2;
            int** a = new int* [rowCount];
            for (int i = 0; i < rowCount; i++) a[i] = new int[colCount];
            a[0][0] = -7;  // ch = 7
            a[0][1] = -1;  // ch = 1
            Part1_SortCols(a, rowCount, colCount, 0);
            Assert::AreEqual(1, Part1_CharCol(a, rowCount, 0));
            Assert::AreEqual(7, Part1_CharCol(a, rowCount, 1));
            for (int i = 0; i < rowCount; i++) delete[] a[i];
            delete[] a;
        }

        // Тест 4: Сума елементів стовпців з від'ємними — col0={-2,4}=2, col1={-6,1}=-5  -3
        TEST_METHOD(TestPart2_SumNegCols_AllNeg)
        {
            int rowCount = 2, colCount = 2;
            int** a = new int* [rowCount];
            for (int i = 0; i < rowCount; i++) a[i] = new int[colCount];
            a[0][0] = -2; a[1][0] = 4;  // сума = 2
            a[0][1] = -6; a[1][1] = 1;  // сума = -5
            int result = Part2_SumNegCols(a, rowCount, colCount, 0);
            Assert::AreEqual(-3, result);  // 2 + (?5) = ?3
            for (int i = 0; i < rowCount; i++) delete[] a[i];
            delete[] a;
        }

        // Тест 5: Жодного від'ємного 0
        TEST_METHOD(TestPart2_SumNegCols_NoNeg)
        {
            int rowCount = 2, colCount = 2;
            int** a = new int* [rowCount];
            for (int i = 0; i < rowCount; i++) a[i] = new int[colCount];
            a[0][0] = 3; a[1][0] = 5;
            a[0][1] = 1; a[1][1] = 9;
            int result = Part2_SumNegCols(a, rowCount, colCount, 0);
            Assert::AreEqual(0, result);
            for (int i = 0; i < rowCount; i++) delete[] a[i];
            delete[] a;
        }
    };
}