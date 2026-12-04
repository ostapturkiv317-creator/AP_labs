// UnitTest_6_3.cpp
// Турків Остап Миколайович, група КН-2630б
// Unit-тест до Лабораторної роботи № 6.3 (ітераційний спосіб).

#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_6_3.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest63
{
    TEST_CLASS(UnitTest63)
    {
    public:

        // звичайна функція Sort для масиву цілих чисел (з повторами)
        TEST_METHOD(TestSortInt)
        {
            int a[] = { 5, -1, 3, 0, 3, -8 };
            int expected[] = { -8, -1, 0, 3, 3, 5 };
            Sort(a, 6);
            for (int i = 0; i < 6; i++)
                Assert::AreEqual(expected[i], a[i]);
        }

        // шаблон Sort<double>
        TEST_METHOD(TestSortTemplateDouble)
        {
            double d[] = { 2.5, -0.5, 7.0, -4.75 };
            double expected[] = { -4.75, -0.5, 2.5, 7.0 };
            Sort<double>(d, 4);
            for (int i = 0; i < 4; i++)
                Assert::AreEqual(expected[i], d[i]);
        }
    };
}
