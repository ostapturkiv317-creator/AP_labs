# ЗВІТ

про виконання лабораторної роботи № 6.2 (рекурсивний спосіб)
«Опрацювання одновимірних масивів ітераційними та рекурсивними способами»
з дисципліни «Алгоритмізація та програмування»
студента групи КН-2630б
**Турків Остап Миколайович**

---

## Умова завдання

**Варіант 33.** Скласти функцію, яка міняє місцями елементи одновимірного масиву **a** із **n** елементів цілого типу так, щоб вони розмістилися у зворотному порядку.

У програмі масив з **n = 15** елементів заповнюється випадковими числами з діапазону **[−20; 50]**, виводиться до і після обернення.

Завдання виконано двома окремими проектами: ітераційним ([Lab_6_2](../Lab_6_2/README.md)) і рекурсивним (**Lab_6_2_r**). Цей звіт — для рекурсивного способу.

## Структурна схема програми

```mermaid
flowchart TD
    M["main()"] --> C["Create(a, size, Low, High, i)"]
    M --> P["Print(a, size, i)"]
    M --> R["Reverse(a, i, j)"]
    C -- "рекурсія" --> C
    P -- "рекурсія" --> P
    R -- "рекурсія" --> R
```

Призначення функцій:

- `Create` і `Print` заповнюють і виводять масив (рекурсивно, з параметром-індексом i);
- `Reverse(a, i, j)` міняє місцями a[i] та a[j] і викликає себе для (i + 1, j − 1); базова задача: i >= j (індекси зустрілися), тоді обмінів більше немає.

## Текст програми

Файл [Lab_6_2_r.cpp](Lab_6_2_r.cpp):

```cpp
// Lab_6_2_r.cpp
// Турків Остап Миколайович, група КН-2630б
// Лабораторна робота № 6.2 (рекурсивний спосіб)
// Опрацювання одновимірних масивів ітераційними та рекурсивними способами.
// Варіант 33: функція, яка міняє місцями елементи одновимірного масиву a
// із n елементів цілого типу так, щоб вони розмістилися в зворотному порядку.

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

void Create(int* a, const int size, const int Low, const int High, int i);
void Print(const int* a, const int size, int i);
void Reverse(int* a, int i, int j);

int main()
{
    srand((unsigned)time(NULL));     // ініціалізація генератора випадкових чисел

    const int n = 15;                // кількість елементів масиву
    int a[n];

    const int Low = -20;             // діапазон значень елементів
    const int High = 50;

    Create(a, n, Low, High, 0);
    cout << "a = ";
    Print(a, n, 0);

    Reverse(a, 0, n - 1);
    cout << "a = ";
    Print(a, n, 0);

    return 0;
}

// заповнює масив випадковими числами з діапазону [Low; High], починаючи з індексу i
void Create(int* a, const int size, const int Low, const int High, int i)
{
    if (i < size)
    {
        a[i] = Low + rand() % (High - Low + 1);
        Create(a, size, Low, High, i + 1);
    }
}

// виводить масив у вигляді рядка, починаючи з індексу i
void Print(const int* a, const int size, int i)
{
    if (i < size)
    {
        cout << setw(4) << a[i];
        Print(a, size, i + 1);
    }
    else
        cout << endl;
}

// розміщує в зворотному порядку елементи масиву з індексами від i до j:
// міняє місцями a[i] і a[j], а потім рекурсивно опрацьовує внутрішню частину
void Reverse(int* a, int i, int j)
{
    if (i < j)
    {
        int tmp = a[i];
        a[i] = a[j];
        a[j] = tmp;
        Reverse(a, i + 1, j - 1);
    }
}
```

## Результати виконання програми

Програму скомпільовано та запущено у Visual Studio Community 2022 (конфігурація Debug | x64) командою **Debug → Start Debugging**. На рядку `return 0;` поставлено точку переривання, щоб вікно консолі з результатами залишалось відкритим. Масив заповнюється випадковими числами. У другому рядку ті самі елементи виведено у зворотному порядку.

![Виконання програми у Visual Studio](screens/run.png)

**Рис. Виконання програми у Visual Studio 2022**

## Посилання на git-репозиторій з проектом

[https://github.com/ostapturkiv317-creator/AP_labs/tree/master/Lab_6_2_r](https://github.com/ostapturkiv317-creator/AP_labs/tree/master/Lab_6_2_r)

## Unit-тест

Проект unit-тесту [UnitTest/UnitTest_6_2_r.cpp](UnitTest/UnitTest_6_2_r.cpp) (Native Unit Test Project) підключає файл програми директивою `#include "../Lab_6_2_r.cpp"`. Тести перевіряють обернення масиву непарної довжини (середній елемент лишається на місці) і парної довжини.

```cpp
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
```

![Test Explorer: усі тести пройдено](screens/tests.png)

**Рис. Результат запуску unit-тестів у вікні Test Explorer**

## Висновки

Я навчився обертати масив рекурсивно: функція Reverse отримує два індекси з різних кінців масиву, міняє місцями ці елементи і викликає себе для індексів, що наближаються один до одного. Рекурсія завершується, коли індекси зустрічаються. Unit-тести перевірили масиви парної і непарної довжини.
