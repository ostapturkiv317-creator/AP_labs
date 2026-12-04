// UnitTest_6_4_r.cpp
// Турків Остап Миколайович, група КН-2630б
// Unit-тест до Лабораторної роботи № 6.4 (рекурсивний спосіб).

#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_6_4_r.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest64r
{
    TEST_CLASS(UnitTest64r)
    {
    public:

        // у діапазоні [-1; 3] лежать 1.5, 3.0, 0.0
        TEST_METHOD(TestCountInRange)
        {
            double a[] = { 1.5, -2.0, 3.0, 7.0, 0.0 };
            Assert::AreEqual(3, CountInRange(a, 5, -1.0, 3.0, 0));
        }

        // максимальний елемент 5.0 (індекс 1), після нього: 2.0 + (-1.0) = 1.0
        TEST_METHOD(TestSumAfterMax)
        {
            double a[] = { 1.0, 5.0, 2.0, -1.0 };
            Assert::AreEqual(1, IndexMax(a, 4, 1, 0));
            Assert::AreEqual(1.0, SumAfterMax(a, 4), 1e-12);
        }

        // парні позиції (0, 2, 4, 6) впорядковуються за спаданням модулів,
        // елементи на непарних позиціях лишаються на місці
        TEST_METHOD(TestSortEvenByAbsDesc)
        {
            double a[] = { 1.0, 9.0, -5.0, 8.0, 3.0, 7.0, -8.0 };
            double expected[] = { -8.0, 9.0, -5.0, 8.0, 3.0, 7.0, 1.0 };
            SortEvenByAbsDesc(a, 7, 0);
            for (int i = 0; i < 7; i++)
                Assert::AreEqual(expected[i], a[i], 1e-12);
        }
    };
}
