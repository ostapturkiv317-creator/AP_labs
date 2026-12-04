# ЗВІТ

про виконання лабораторної роботи № 6.2 (ітераційний спосіб)
«Опрацювання одновимірних масивів ітераційними та рекурсивними способами»
з дисципліни «Алгоритмізація та програмування»
студента групи КН-2630б
**Турків Остап Миколайович**

---

## Умова завдання

**Варіант 33.** Скласти функцію, яка міняє місцями елементи одновимірного масиву **a** із **n** елементів цілого типу так, щоб вони розмістилися у зворотному порядку.

У програмі масив з **n = 15** елементів заповнюється випадковими числами з діапазону **[−20; 50]**, виводиться до і після обернення.

Завдання виконано двома окремими проектами: ітераційним (**Lab_6_2**) і рекурсивним ([Lab_6_2_r](../Lab_6_2_r/README.md)). Цей звіт — для ітераційного способу.

## Структурна схема програми

```mermaid
flowchart TD
    M["main()"] --> C["Create(a, size, Low, High)"]
    M --> P["Print(a, size)"]
    M --> R["Reverse(a, size)"]
```

Призначення функцій:

- `Create` і `Print` заповнюють і виводять масив;
- `Reverse(a, size)` міняє місцями a[i] та a[size − 1 − i] для i від 0 до size / 2 − 1; середній елемент масиву непарної довжини залишається на місці.

## Текст програми

Файл [Lab_6_2.cpp](Lab_6_2.cpp):

```cpp
// Lab_6_2.cpp
// Турків Остап Миколайович, група КН-2630б
// Лабораторна робота № 6.2 (ітераційний спосіб)
// Опрацювання одновимірних масивів ітераційними та рекурсивними способами.
// Варіант 33: функція, яка міняє місцями елементи одновимірного масиву a
// із n елементів цілого типу так, щоб вони розмістилися в зворотному порядку.

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

void Create(int* a, const int size, const int Low, const int High);
void Print(const int* a, const int size);
void Reverse(int* a, const int size);

int main()
{
    srand((unsigned)time(NULL));     // ініціалізація генератора випадкових чисел

    const int n = 15;                // кількість елементів масиву
    int a[n];

    const int Low = -20;             // діапазон значень елементів
    const int High = 50;

    Create(a, n, Low, High);
    cout << "a = ";
    Print(a, n);

    Reverse(a, n);
    cout << "a = ";
    Print(a, n);

    return 0;
}

// заповнює масив випадковими числами з діапазону [Low; High]
void Create(int* a, const int size, const int Low, const int High)
{
    for (int i = 0; i < size; i++)
        a[i] = Low + rand() % (High - Low + 1);
}

// виводить масив у вигляді рядка
void Print(const int* a, const int size)
{
    for (int i = 0; i < size; i++)
        cout << setw(4) << a[i];
    cout << endl;
}

// розміщує елементи масиву в зворотному порядку:
// міняє місцями перший і останній, другий і передостанній і т.д.
void Reverse(int* a, const int size)
{
    for (int i = 0, j = size - 1; i < j; i++, j--)
    {
        int tmp = a[i];
        a[i] = a[j];
        a[j] = tmp;
    }
}
```

## Результати виконання програми

Програму скомпільовано та запущено у Visual Studio Community 2022 (конфігурація Debug | x64) командою **Debug → Start Debugging**. На рядку `return 0;` поставлено точку переривання, щоб вікно консолі з результатами залишалось відкритим. Масив заповнюється випадковими числами. У другому рядку ті самі елементи виведено у зворотному порядку.

![Виконання програми у Visual Studio](screens/run.png)

**Рис. Виконання програми у Visual Studio 2022**

## Посилання на git-репозиторій з проектом

[https://github.com/ostapturkiv317-creator/AP_labs/tree/master/Lab_6_2](https://github.com/ostapturkiv317-creator/AP_labs/tree/master/Lab_6_2)

## Unit-тест

Проект unit-тесту [UnitTest/UnitTest_6_2.cpp](UnitTest/UnitTest_6_2.cpp) (Native Unit Test Project) підключає файл програми директивою `#include "../Lab_6_2.cpp"`. Тести перевіряють обернення масиву непарної довжини (середній елемент лишається на місці) і парної довжини.

```cpp
// UnitTest_6_2.cpp
// Турків Остап Миколайович, група КН-2630б
// Unit-тест до Лабораторної роботи № 6.2 (ітераційний спосіб).

#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_6_2.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest62
{
    TEST_CLASS(UnitTest62)
    {
    public:

        // непарна кількість елементів: середній елемент лишається на місці
        TEST_METHOD(TestReverseOdd)
        {
            int a[] = { 1, 2, 3, 4, 5 };
            int expected[] = { 5, 4, 3, 2, 1 };
            Reverse(a, 5);
            for (int i = 0; i < 5; i++)
                Assert::AreEqual(expected[i], a[i]);
        }

        // парна кількість елементів
        TEST_METHOD(TestReverseEven)
        {
            int a[] = { -7, 0, 12, 3 };
            int expected[] = { 3, 12, 0, -7 };
            Reverse(a, 4);
            for (int i = 0; i < 4; i++)
                Assert::AreEqual(expected[i], a[i]);
        }
    };
}
```

![Test Explorer: усі тести пройдено](screens/tests.png)

**Рис. Результат запуску unit-тестів у вікні Test Explorer**

## Висновки

Я навчився опрацьовувати одновимірний масив ітераційним способом: для обертання достатньо пройти лише половину масиву і поміняти місцями симетричні елементи a[i] та a[size − 1 − i]. Unit-тести перевірили масиви парної і непарної довжини.
