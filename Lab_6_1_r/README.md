# ЗВІТ

про виконання лабораторної роботи № 6.1 (рекурсивний спосіб)
«Пошук елементів одновимірного масиву ітераційним та рекурсивним способом»
з дисципліни «Алгоритмізація та програмування»
студента групи КН-2630б
**Турків Остап Миколайович**

---

## Умова завдання

**Варіант 33.** Сформувати одновимірний масив **b** із **24** цілих чисел, елементи якого набувають випадкових значень з діапазону **[−15; 75]**. Критерій: **всі парні, крім додатних**, тобто парні елементи, які не більші за нуль.

Потрібно:

1. обчислити кількість та суму елементів, які задовольняють критерій;
2. замінити нулями елементи, які задовольняють критерій;
3. вивести масив до і після зміни, а також кількість і суму.

Завдання виконано двома окремими проектами: ітераційним ([Lab_6_1](../Lab_6_1/README.md)) і рекурсивним (**Lab_6_1_r**). Цей звіт — для рекурсивного способу.

## Структурна схема програми

```mermaid
flowchart TD
    M["main()"] --> C["Create(b, size, Low, High, i)"]
    M --> P["Print(b, size, i)"]
    M --> K["Count(b, size, i)"]
    M --> S["Sum(b, size, i)"]
    M --> Z["ReplaceWithZeros(b, size, i)"]
    K --> I["IsMatch(x)"]
    S --> I
    Z --> I
    C -- "рекурсія" --> C
    P -- "рекурсія" --> P
    K -- "рекурсія" --> K
    S -- "рекурсія" --> S
    Z -- "рекурсія" --> Z
```

Призначення функцій:

- `Create` заповнює масив випадковими числами з діапазону [Low; High]; рекурсивний виклик для i + 1, базова задача i == size;
- `Print` виводить масив у рядок; базова задача i == size — перехід на новий рядок;
- `IsMatch` перевіряє критерій варіанта: `x % 2 == 0 && x <= 0`;
- `Count` і `Sum` повертають кількість і суму елементів, що задовольняють критерій; кожен виклик додає внесок a[i] до результату виклику для i + 1, базова задача i == size повертає 0;
- `ReplaceWithZeros` замінює такі елементи нулями (рекурсивно, від i до кінця масиву).

## Текст програми

Файл [Lab_6_1_r.cpp](Lab_6_1_r.cpp):

```cpp
// Lab_6_1_r.cpp
// Турків Остап Миколайович, група КН-2630б
// Лабораторна робота № 6.1 (рекурсивний спосіб)
// Пошук елементів одновимірного масиву ітераційним та рекурсивним способом.
// Варіант 33: масив b із 24 цілих елементів з діапазону [-15; 75];
// критерій - всі парні, крім додатних (тобто парні елементи, що <= 0).

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

void Create(int* b, const int size, const int Low, const int High, int i);
void Print(const int* b, const int size, int i);
bool IsMatch(const int x);
int Count(const int* b, const int size, int i);
int Sum(const int* b, const int size, int i);
void ReplaceWithZeros(int* b, const int size, int i);

int main()
{
    srand((unsigned)time(NULL));     // ініціалізація генератора випадкових чисел

    const int n = 24;                // кількість елементів масиву
    int b[n];

    const int Low = -15;             // діапазон значень елементів
    const int High = 75;

    Create(b, n, Low, High, 0);
    cout << "b = ";
    Print(b, n, 0);

    cout << "Count = " << Count(b, n, 0) << endl;
    cout << "Sum   = " << Sum(b, n, 0) << endl;

    ReplaceWithZeros(b, n, 0);
    cout << "b = ";
    Print(b, n, 0);

    return 0;
}

// заповнює масив випадковими числами з діапазону [Low; High], починаючи з індексу i
void Create(int* b, const int size, const int Low, const int High, int i)
{
    if (i < size)
    {
        b[i] = Low + rand() % (High - Low + 1);
        Create(b, size, Low, High, i + 1);
    }
}

// виводить масив у вигляді рядка, починаючи з індексу i
void Print(const int* b, const int size, int i)
{
    if (i < size)
    {
        cout << setw(4) << b[i];
        Print(b, size, i + 1);
    }
    else
        cout << endl;
}

// критерій варіанта: елемент парний і не додатний
bool IsMatch(const int x)
{
    return x % 2 == 0 && x <= 0;
}

// повертає кількість елементів з індексами від i до size-1, що задовольняють критерій
int Count(const int* b, const int size, int i)
{
    if (i >= size)
        return 0;
    return (IsMatch(b[i]) ? 1 : 0) + Count(b, size, i + 1);
}

// повертає суму елементів з індексами від i до size-1, що задовольняють критерій
int Sum(const int* b, const int size, int i)
{
    if (i >= size)
        return 0;
    return (IsMatch(b[i]) ? b[i] : 0) + Sum(b, size, i + 1);
}

// замінює нулями елементи, що задовольняють критерій, починаючи з індексу i
void ReplaceWithZeros(int* b, const int size, int i)
{
    if (i < size)
    {
        if (IsMatch(b[i]))
            b[i] = 0;
        ReplaceWithZeros(b, size, i + 1);
    }
}
```

## Результати виконання програми

Програму скомпільовано та запущено у Visual Studio Community 2022 (конфігурація Debug | x64) командою **Debug → Start Debugging**. На рядку `return 0;` поставлено точку переривання, щоб вікно консолі з результатами залишалось відкритим. Масив заповнюється випадковими числами, тому при кожному запуску результат інший. Кількість і суму у виведенні легко перевірити вручну: у другому рядку масиву на місцях парних недодатних елементів стоять нулі.

![Виконання програми у Visual Studio](screens/run.png)

**Рис. Виконання програми у Visual Studio 2022**

## Посилання на git-репозиторій з проектом

[https://github.com/ostapturkiv317-creator/AP_labs/tree/master/Lab_6_1_r](https://github.com/ostapturkiv317-creator/AP_labs/tree/master/Lab_6_1_r)

## Unit-тест

Проект unit-тесту [UnitTest/UnitTest_6_1_r.cpp](UnitTest/UnitTest_6_1_r.cpp) (Native Unit Test Project) підключає файл програми директивою `#include "../Lab_6_1_r.cpp"`. Тести перевіряють функції `Count`, `Sum` і `ReplaceWithZeros` на масиві {−4, 3, 0, 6, −15, −2, 7}: критерій задовольняють −4, 0, −2, тому кількість 3, сума −6, а після заміни масив дорівнює {0, 3, 0, 6, −15, 0, 7}.

```cpp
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
```

![Test Explorer: усі тести пройдено](screens/tests.png)

**Рис. Результат запуску unit-тестів у вікні Test Explorer**

## Висновки

Я навчився виконувати пошук елементів одновимірного масиву рекурсивним способом. Замість циклу функція отримує індекс поточного елемента i, опрацьовує a[i] і викликає себе для i + 1; базовою задачею є i == size. Перевірку критерію винесено в окрему функцію IsMatch, тому кількість, сума і заміна нулями використовують одну й ту саму умову. Unit-тести підтвердили, що рекурсивні функції дають такі самі результати, як ітераційні.
