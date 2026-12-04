# ЗВІТ

про виконання лабораторної роботи № 6.3 (ітераційний спосіб)
«Опрацювання одновимірних масивів за допомогою звичайних функцій та шаблонів»
з дисципліни «Алгоритмізація та програмування»
студента групи КН-2630б
**Турків Остап Миколайович**

---

## Умова завдання

**Варіант 33.** Скласти функцію, яка впорядковує за не спаданням елементи одновимірного масиву.

Завдання виконати двічі: спочатку за допомогою звичайних функцій для масиву цілих чисел, потім за допомогою шаблонів функцій. Шаблон перевірено на масиві цілих чисел (T = int) і на масиві дійсних чисел (T = double).

Завдання виконано двома окремими проектами: ітераційним (**Lab_6_3**) і рекурсивним ([Lab_6_3_r](../Lab_6_3_r/README.md)). Цей звіт — для ітераційного способу.

## Структурна схема програми

```mermaid
flowchart TD
    M["main()"] --> C["Create(a, size, Low, High)"]
    M --> P["Print(int* a, size)"]
    M --> S["Sort(int* a, size)"]
    M --> PT["Print#60;T#62;(a, size)"]
    M --> ST["Sort#60;T#62;(a, size)"]
```

Призначення функцій:

- звичайні функції `Create`, `Print`, `Sort` працюють лише з масивом типу int;
- `Sort` реалізує сортування вибором: на кожному кроці найменший елемент решти масиву ставиться на позицію i;
- шаблони `Print<T>` і `Sort<T>` мають той самий алгоритм, але тип елементів T визначається під час виклику (`Sort<int>`, `Sort<double>`).

## Текст програми

Файл [Lab_6_3.cpp](Lab_6_3.cpp):

```cpp
// Lab_6_3.cpp
// Турків Остап Миколайович, група КН-2630б
// Лабораторна робота № 6.3 (ітераційний спосіб)
// Опрацювання одновимірних масивів за допомогою звичайних функцій та шаблонів.
// Варіант 33: функція, яка впорядковує за не спаданням елементи масиву.

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

// звичайні функції для масиву цілих чисел
void Create(int* a, const int size, const int Low, const int High);
void Print(const int* a, const int size);
void Sort(int* a, const int size);

// шаблони функцій для масиву елементів довільного типу T
template <typename T>
void Print(const T* a, const int size);
template <typename T>
void Sort(T* a, const int size);

int main()
{
    srand((unsigned)time(NULL));     // ініціалізація генератора випадкових чисел

    const int n = 15;                // кількість елементів масиву
    int a[n];                        // масив для звичайних функцій
    int b[n];                        // копія масиву для шаблонів

    Create(a, n, -20, 50);
    for (int i = 0; i < n; i++)
        b[i] = a[i];

    // 1) звичайні функції
    cout << "Ordinary functions:" << endl;
    cout << "a = ";
    Print(a, n);
    Sort(a, n);
    cout << "a = ";
    Print(a, n);

    // 2) шаблони функцій для масиву цілих чисел
    cout << endl << "Templates, T = int:" << endl;
    cout << "b = ";
    Print<int>(b, n);
    Sort<int>(b, n);
    cout << "b = ";
    Print<int>(b, n);

    // 3) той самий шаблон для масиву дійсних чисел
    const int m = 8;
    double d[m] = { 3.5, -1.25, 7.0, 0.0, -4.75, 2.5, 7.0, -0.5 };
    cout << endl << "Templates, T = double:" << endl;
    cout << "d = ";
    Print<double>(d, m);
    Sort<double>(d, m);
    cout << "d = ";
    Print<double>(d, m);

    return 0;
}

// заповнює масив випадковими цілими числами з діапазону [Low; High]
void Create(int* a, const int size, const int Low, const int High)
{
    for (int i = 0; i < size; i++)
        a[i] = Low + rand() % (High - Low + 1);
}

// виводить масив цілих чисел у вигляді рядка
void Print(const int* a, const int size)
{
    for (int i = 0; i < size; i++)
        cout << setw(4) << a[i];
    cout << endl;
}

// впорядковує масив цілих чисел за не спаданням (сортування вибором)
void Sort(int* a, const int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        int imin = i;                       // індекс найменшого серед a[i..size-1]
        for (int j = i + 1; j < size; j++)
            if (a[j] < a[imin])
                imin = j;
        int tmp = a[i];
        a[i] = a[imin];
        a[imin] = tmp;
    }
}

// шаблон: виводить масив у вигляді рядка
template <typename T>
void Print(const T* a, const int size)
{
    for (int i = 0; i < size; i++)
        cout << setw(6) << a[i];
    cout << endl;
}

// шаблон: впорядковує масив за не спаданням (сортування вибором)
template <typename T>
void Sort(T* a, const int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        int imin = i;
        for (int j = i + 1; j < size; j++)
            if (a[j] < a[imin])
                imin = j;
        T tmp = a[i];
        a[i] = a[imin];
        a[imin] = tmp;
    }
}
```

## Результати виконання програми

Програму скомпільовано та запущено у Visual Studio Community 2022 (конфігурація Debug | x64) командою **Debug → Start Debugging**. На рядку `return 0;` поставлено точку переривання, щоб вікно консолі з результатами залишалось відкритим. Масив цілих чисел заповнюється випадково, копія b має ті самі значення, тому звичайна функція і шаблон дають однаковий результат. Масив d з дійсними числами задано в програмі; його впорядковано тим самим шаблоном Sort<double>.

![Виконання програми у Visual Studio](screens/run.png)

**Рис. Виконання програми у Visual Studio 2022**

## Посилання на git-репозиторій з проектом

[https://github.com/ostapturkiv317-creator/AP_labs/tree/master/Lab_6_3](https://github.com/ostapturkiv317-creator/AP_labs/tree/master/Lab_6_3)

## Unit-тест

Проект unit-тесту [UnitTest/UnitTest_6_3.cpp](UnitTest/UnitTest_6_3.cpp) (Native Unit Test Project) підключає файл програми директивою `#include "../Lab_6_3.cpp"`. Тести перевіряють сортування масиву цілих чисел звичайною функцією і сортування масиву дійсних чисел шаблоном `Sort<double>`.

```cpp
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
```

![Test Explorer: усі тести пройдено](screens/tests.png)

**Рис. Результат запуску unit-тестів у вікні Test Explorer**

## Висновки

Я навчився опрацьовувати масиви за допомогою звичайних функцій та шаблонів функцій. Звичайна функція Sort працює лише з int, а шаблон Sort<T> з тим самим алгоритмом сортування вибором впорядковує масиви будь-якого типу, для якого визначено операцію «<». Це перевірено на масивах int і double.
