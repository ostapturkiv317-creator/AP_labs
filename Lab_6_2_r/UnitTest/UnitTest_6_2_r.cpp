// UnitTest_6_2_r.cpp
// Турків Остап Миколайович, група КН-2630б
// Unit-тест до Лабораторної роботи № 6.2 (рекурсивний спосіб).

#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_6_2_r.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest62r
{
    TEST_CLASS(UnitTest62r)
    {
    public:

        // непарна кількість елементів: середній елемент лишається на місці
        TEST_METHOD(TestReverseOdd)
        {
            int a[] = { 1, 2, 3, 4, 5 };
            int expected[] = { 5, 4, 3, 2, 1 };
            Reverse(a, 0, 4);
            for (int i = 0; i < 5; i++)
                Assert::AreEqual(expected[i], a[i]);
        }

        // парна кількість елементів
        TEST_METHOD(TestReverseEven)
        {
            int a[] = { -7, 0, 12, 3 };
            int expected[] = { 3, 12, 0, -7 };
            Reverse(a, 0, 3);
            for (int i = 0; i < 4; i++)
                Assert::AreEqual(expected[i], a[i]);
        }
    };
}
