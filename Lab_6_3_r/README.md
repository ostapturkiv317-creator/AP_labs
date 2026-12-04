# ЗВІТ

про виконання лабораторної роботи № 6.3 (рекурсивний спосіб)
«Опрацювання одновимірних масивів за допомогою звичайних функцій та шаблонів»
з дисципліни «Алгоритмізація та програмування»
студента групи КН-2630б
**Турків Остап Миколайович**

---

## Умова завдання

**Варіант 33.** Скласти функцію, яка впорядковує за не спаданням елементи одновимірного масиву.

Завдання виконати двічі: спочатку за допомогою звичайних функцій для масиву цілих чисел, потім за допомогою шаблонів функцій. Шаблон перевірено на масиві цілих чисел (T = int) і на масиві дійсних чисел (T = double).

Завдання виконано двома окремими проектами: ітераційним ([Lab_6_3](../Lab_6_3/README.md)) і рекурсивним (**Lab_6_3_r**). Цей звіт — для рекурсивного способу.

## Структурна схема програми

```mermaid
flowchart TD
    M["main()"] --> C["Create(a, size, Low, High, i)"]
    M --> P["Print(int* a, size, i)"]
    M --> S["Sort(int* a, size, i)"]
    S --> I["IndexMin(int* a, size, i, imin)"]
    M --> PT["Print#60;T#62;(a, size, i)"]
    M --> ST["Sort#60;T#62;(a, size, i)"]
    ST --> IT["IndexMin#60;T#62;(a, size, i, imin)"]
    C -- "рекурсія" --> C
    P -- "рекурсія" --> P
    S -- "рекурсія" --> S
    I -- "рекурсія" --> I
    PT -- "рекурсія" --> PT
    ST -- "рекурсія" --> ST
    IT -- "рекурсія" --> IT
```

Призначення функцій:

- звичайні функції `Create`, `Print`, `Sort` працюють лише з масивом типу int; `IndexMin(a, size, i, imin)` рекурсивно шукає індекс найменшого елемента серед a[i..size−1];
- `Sort` реалізує сортування вибором: на кожному кроці найменший елемент решти масиву ставиться на позицію i; рекурсивний виклик для i + 1, базова задача i >= size − 1;
- шаблони `Print<T>`, `IndexMin<T>` і `Sort<T>` мають той самий алгоритм, але тип елементів T визначається під час виклику (`Sort<int>`, `Sort<double>`).

## Текст програми

Файл [Lab_6_3_r.cpp](Lab_6_3_r.cpp):

```cpp
// Lab_6_3_r.cpp
// Турків Остап Миколайович, група КН-2630б
// Лабораторна робота № 6.3 (рекурсивний спосіб)
// Опрацювання одновимірних масивів за допомогою звичайних функцій та шаблонів.
// Варіант 33: функція, яка впорядковує за не спаданням елементи масиву.

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

// звичайні рекурсивні функції для масиву цілих чисел
void Create(int* a, const int size, const int Low, const int High, int i);
void Print(const int* a, const int size, int i);
int IndexMin(const int* a, const int size, int i, int imin);
void Sort(int* a, const int size, int i);

// рекурсивні шаблони функцій для масиву елементів довільного типу T
template <typename T>
void Print(const T* a, const int size, int i);
template <typename T>
int IndexMin(const T* a, const int size, int i, int imin);
template <typename T>
void Sort(T* a, const int size, int i);

int main()
{
    srand((unsigned)time(NULL));     // ініціалізація генератора випадкових чисел

    const int n = 15;                // кількість елементів масиву
    int a[n];                        // масив для звичайних функцій
    int b[n];                        // копія масиву для шаблонів

    Create(a, n, -20, 50, 0);
    for (int i = 0; i < n; i++)
        b[i] = a[i];

    // 1) звичайні функції
    cout << "Ordinary functions:" << endl;
    cout << "a = ";
    Print(a, n, 0);
    Sort(a, n, 0);
    cout << "a = ";
    Print(a, n, 0);

    // 2) шаблони функцій для масиву цілих чисел
    cout << endl << "Templates, T = int:" << endl;
    cout << "b = ";
    Print<int>(b, n, 0);
    Sort<int>(b, n, 0);
    cout << "b = ";
    Print<int>(b, n, 0);

    // 3) той самий шаблон для масиву дійсних чисел
    const int m = 8;
    double d[m] = { 3.5, -1.25, 7.0, 0.0, -4.75, 2.5, 7.0, -0.5 };
    cout << endl << "Templates, T = double:" << endl;
    cout << "d = ";
    Print<double>(d, m, 0);
    Sort<double>(d, m, 0);
    cout << "d = ";
    Print<double>(d, m, 0);

    return 0;
}

// заповнює масив випадковими цілими числами з діапазону [Low; High], починаючи з індексу i
void Create(int* a, const int size, const int Low, const int High, int i)
{
    if (i < size)
    {
        a[i] = Low + rand() % (High - Low + 1);
        Create(a, size, Low, High, i + 1);
    }
}

// виводить масив цілих чисел у вигляді рядка, починаючи з індексу i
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

// повертає індекс найменшого елемента серед a[i..size-1];
// imin - індекс найменшого серед уже переглянутих елементів
int IndexMin(const int* a, const int size, int i, int imin)
{
    if (i >= size)
        return imin;
    if (a[i] < a[imin])
        imin = i;
    return IndexMin(a, size, i + 1, imin);
}

// впорядковує за не спаданням елементи a[i..size-1] (рекурсивне сортування вибором)
void Sort(int* a, const int size, int i)
{
    if (i < size - 1)
    {
        int imin = IndexMin(a, size, i + 1, i);
        int tmp = a[i];
        a[i] = a[imin];
        a[imin] = tmp;
        Sort(a, size, i + 1);
    }
}

// шаблон: виводить масив у вигляді рядка, починаючи з індексу i
template <typename T>
void Print(const T* a, const int size, int i)
{
    if (i < size)
    {
        cout << setw(6) << a[i];
        Print<T>(a, size, i + 1);
    }
    else
        cout << endl;
}

// шаблон: повертає індекс найменшого елемента серед a[i..size-1]
template <typename T>
int IndexMin(const T* a, const int size, int i, int imin)
{
    if (i >= size)
        return imin;
    if (a[i] < a[imin])
        imin = i;
    return IndexMin<T>(a, size, i + 1, imin);
}

// шаблон: впорядковує за не спаданням елементи a[i..size-1]
template <typename T>
void Sort(T* a, const int size, int i)
{
    if (i < size - 1)
    {
        int imin = IndexMin<T>(a, size, i + 1, i);
        T tmp = a[i];
        a[i] = a[imin];
        a[imin] = tmp;
        Sort<T>(a, size, i + 1);
    }
}
```

## Результати виконання програми

Програму скомпільовано та запущено у Visual Studio Community 2022 (конфігурація Debug | x64) командою **Debug → Start Debugging**. На рядку `return 0;` поставлено точку переривання, щоб вікно консолі з результатами залишалось відкритим. Масив цілих чисел заповнюється випадково, копія b має ті самі значення, тому звичайна функція і шаблон дають однаковий результат. Масив d з дійсними числами задано в програмі; його впорядковано тим самим шаблоном Sort<double>.

![Виконання програми у Visual Studio](screens/run.png)

**Рис. Виконання програми у Visual Studio 2022**

## Посилання на git-репозиторій з проектом

[https://github.com/ostapturkiv317-creator/AP_labs/tree/master/Lab_6_3_r](https://github.com/ostapturkiv317-creator/AP_labs/tree/master/Lab_6_3_r)

## Unit-тест

Проект unit-тесту [UnitTest/UnitTest_6_3_r.cpp](UnitTest/UnitTest_6_3_r.cpp) (Native Unit Test Project) підключає файл програми директивою `#include "../Lab_6_3_r.cpp"`. Тести перевіряють сортування масиву цілих чисел звичайною функцією і сортування масиву дійсних чисел шаблоном `Sort<double>`. Додатково перевіряється рекурсивна функція `IndexMin`.

```cpp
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
```

![Test Explorer: усі тести пройдено](screens/tests.png)

**Рис. Результат запуску unit-тестів у вікні Test Explorer**

## Висновки

Я навчився реалізовувати сортування вибором рекурсивно, як звичайними функціями, так і шаблонами функцій. Пошук індексу найменшого елемента теж виконується рекурсивно, тому в програмі немає жодного циклу, окрім копіювання масиву. Шаблон Sort<T> працює для масивів int і double без зміни коду.
