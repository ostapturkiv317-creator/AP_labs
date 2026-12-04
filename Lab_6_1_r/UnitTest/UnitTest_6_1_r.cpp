// UnitTest_6_1_r.cpp
// Турків Остап Миколайович, група КН-2630б
// Unit-тест до Лабораторної роботи № 6.1 (рекурсивний спосіб).

#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_6_1_r.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest61r
{
    TEST_CLASS(UnitTest61r)
    {
    public:

        // парні недодатні елементи: -4, 0, -2 -> кількість 3
        TEST_METHOD(TestCount)
        {
            int b[] = { -4, 3, 0, 6, -15, -2, 7 };
            Assert::AreEqual(3, Count(b, 7, 0));
        }

        // сума парних недодатних: -4 + 0 + (-2) = -6
        TEST_METHOD(TestSum)
        {
            int b[] = { -4, 3, 0, 6, -15, -2, 7 };
            Assert::AreEqual(-6, Sum(b, 7, 0));
        }

        // після заміни нулями парних недодатних інші елементи не змінюються
        TEST_METHOD(TestReplaceWithZeros)
        {
            int b[] = { -4, 3, 0, 6, -15, -2, 7 };
            int expected[] = { 0, 3, 0, 6, -15, 0, 7 };
            ReplaceWithZeros(b, 7, 0);
            for (int i = 0; i < 7; i++)
                Assert::AreEqual(expected[i], b[i]);
        }
    };
}
