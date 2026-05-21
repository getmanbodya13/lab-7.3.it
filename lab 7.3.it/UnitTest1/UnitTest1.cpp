#include "pch.h"
#include "CppUnitTest.h"
#include "..\lab 7.3.it\lab 7.3.it.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest12
{
    TEST_CLASS(UnitTest12)
    {
    public:

        TEST_METHOD(TestFindFirstRowWithPositive)
        {
            int rows = 3;
            int cols = 3;
            int** A = new int* [rows];
            for (int i = 0; i < rows; i++)
                A[i] = new int[cols];

            A[0][0] = 0;  A[0][1] = -5; A[0][2] = 0;
            A[1][0] = -2; A[1][1] = 3;  A[1][2] = -1;
            A[2][0] = 4;  A[2][1] = 0;  A[2][2] = 7;

            int result = FindFirstRowWithPositive(A, rows, cols);

            Assert::AreEqual(1, result);

            for (int i = 0; i < rows; i++)
                delete[] A[i];
            delete[] A;
        }
    };
}