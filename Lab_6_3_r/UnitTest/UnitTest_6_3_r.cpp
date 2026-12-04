// UnitTest_6_3_r.cpp
// Турків Остап Миколайович, група КН-2630б
// Unit-тест до Лабораторної роботи № 6.3 (рекурсивний спосіб).

#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_6_3_r.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest63r
{
    TEST_CLASS(UnitTest63r)
    {
    public:

        // рекурсивна функція IndexMin
        TEST_METHOD(TestIndexMin)
        {
            int a[] = { 5, -1, 3, -8, 0 };
            Assert::AreEqual(3, IndexMin(a, 5, 1, 0));
        }

        // звичайна рекурсивна функція Sort для масиву цілих чисел
        TEST_METHOD(TestSortInt)
        {
            int a[] = { 5, -1, 3, 0, 3, -8 };
            int expected[] = { -8, -1, 0, 3, 3, 5 };
            Sort(a, 6, 0);
            for (int i = 0; i < 6; i++)
                Assert::AreEqual(expected[i], a[i]);
        }

        // рекурсивний шаблон Sort<double>
        TEST_METHOD(TestSortTemplateDouble)
        {
            double d[] = { 2.5, -0.5, 7.0, -4.75 };
            double expected[] = { -4.75, -0.5, 2.5, 7.0 };
            Sort<double>(d, 4, 0);
            for (int i = 0; i < 4; i++)
                Assert::AreEqual(expected[i], d[i]);
        }
    };
}
