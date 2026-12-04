# ЗВІТ

про виконання лабораторної роботи № 6.4 (рекурсивний спосіб)
«Опрацювання та впорядкування одновимірних динамічних масивів»
з дисципліни «Алгоритмізація та програмування»
студента групи КН-2630б
**Турків Остап Миколайович**

---

## Умова завдання

**Варіант 33.** У динамічному масиві, що складається з **n** дійсних елементів, обчислити:

1. кількість елементів масиву, що лежать в діапазоні від **A** до **B**;
2. суму елементів масиву, розташованих після максимального елемента.

Впорядкувати **парні** елементи масиву за спаданням модулів, зберігши попереднє розташування інших елементів.

Параметри **n**, **A**, **B** вводяться з клавіатури. Оскільки елементи масиву дійсні, парність значення для них не визначена, тому **парними вважаються елементи з парними індексами**: a[0], a[2], a[4], … Елементи з непарними індексами залишаються на своїх місцях.

Завдання виконано двома окремими проектами: ітераційним ([Lab_6_4](../Lab_6_4/README.md)) і рекурсивним (**Lab_6_4_r**). Цей звіт — для рекурсивного способу.

## Структурна схема програми

```mermaid
flowchart TD
    M["main()"] --> C["Create(a, size, Low, High, i)"]
    M --> P["Print(a, size, i)"]
    M --> K["CountInRange(a, size, lo, hi, i)"]
    M --> X["IndexMax(a, size, i, imax)"]
    M --> SA["SumAfterMax(a, size)"]
    SA --> X
    SA --> S["Sum(a, size, i)"]
    M --> O["SortEvenByAbsDesc(a, size, i)"]
    O --> XA["IndexMaxAbs(a, size, i, k)"]
    C -- "рекурсія" --> C
    P -- "рекурсія" --> P
    K -- "рекурсія" --> K
    X -- "рекурсія" --> X
    S -- "рекурсія" --> S
    O -- "рекурсія" --> O
    XA -- "рекурсія" --> XA
```

Призначення функцій:

- масив створюється динамічно: `double* a = new double[n]`, а в кінці програми знищується: `delete[] a`;
- `Create` заповнює масив випадковими дійсними числами з [−10; 10] з кроком 0.01 (рекурсивно);
- `CountInRange` рахує елементи з діапазону [A; B] (межі включно; якщо A > B, межі міняються місцями); рекурсія по індексу i;
- `IndexMax` повертає індекс першого максимального елемента, `SumAfterMax` — суму елементів після нього (через рекурсивну функцію `Sum(a, size, i)`);
- `SortEvenByAbsDesc(a, size, i)` — рекурсивне сортування вибором лише по позиціях 0, 2, 4, …: `IndexMaxAbs` (теж рекурсивна, крок 2) знаходить елемент з найбільшим модулем серед a[i], a[i+2], …, він міняється місцями з a[i], далі виклик для i + 2.

## Текст програми

Файл [Lab_6_4_r.cpp](Lab_6_4_r.cpp):

```cpp
// Lab_6_4_r.cpp
// Турків Остап Миколайович, група КН-2630б
// Лабораторна робота № 6.4 (рекурсивний спосіб)
// Опрацювання та впорядкування одновимірних динамічних масивів.
// Варіант 33. У динамічному масиві з n дійсних елементів:
//   1.1) обчислити кількість елементів, що лежать в діапазоні від A до B;
//   1.2) обчислити суму елементів, розташованих після максимального елемента;
//   2)   впорядкувати парні елементи масиву за спаданням модулів,
//        зберігши попереднє розташування інших елементів.
// Оскільки елементи масиву дійсні, парними вважаються елементи з парними
// індексами: a[0], a[2], a[4], ...
// Параметри n, A, B вводяться з клавіатури.

#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace std;

void Create(double* a, const int size, const double Low, const double High, int i);
void Print(const double* a, const int size, int i);
int CountInRange(const double* a, const int size, const double lo, const double hi, int i);
int IndexMax(const double* a, const int size, int i, int imax);
double Sum(const double* a, const int size, int i);
double SumAfterMax(const double* a, const int size);
int IndexMaxAbs(const double* a, const int size, int i, int k);
void SortEvenByAbsDesc(double* a, const int size, int i);

int main()
{
    srand((unsigned)time(NULL));     // ініціалізація генератора випадкових чисел

    int n;                           // кількість елементів масиву
    double A, B;                     // межі діапазону для п. 1.1
    cout << "n = "; cin >> n;
    cout << "A = "; cin >> A;
    cout << "B = "; cin >> B;
    if (n <= 0)
    {
        cout << "n must be positive" << endl;
        return 1;
    }

    double* a = new double[n];       // створення динамічного масиву

    Create(a, n, -10.0, 10.0, 0);
    cout << endl << "a = ";
    cout << fixed << setprecision(2);
    Print(a, n, 0);

    const double lo = A < B ? A : B; // межі діапазону в порядку зростання
    const double hi = A < B ? B : A;
    cout << "Count in [A; B] = " << CountInRange(a, n, lo, hi, 0) << endl;
    cout << "Index of max    = " << IndexMax(a, n, 1, 0) << endl;
    cout << "Sum after max   = " << SumAfterMax(a, n) << endl;

    SortEvenByAbsDesc(a, n, 0);
    cout << "a = ";
    Print(a, n, 0);

    delete[] a;                      // знищення динамічного масиву
    return 0;
}

// заповнює масив випадковими дійсними числами з [Low; High] (крок 0.01), починаючи з індексу i
void Create(double* a, const int size, const double Low, const double High, int i)
{
    if (i < size)
    {
        const int steps = (int)((High - Low) * 100);
        a[i] = Low + (rand() % (steps + 1)) / 100.0;
        Create(a, size, Low, High, i + 1);
    }
}

// виводить масив у вигляді рядка, починаючи з індексу i
void Print(const double* a, const int size, int i)
{
    if (i < size)
    {
        cout << setw(7) << a[i];
        Print(a, size, i + 1);
    }
    else
        cout << endl;
}

// повертає кількість елементів a[i..size-1], що лежать в діапазоні [lo; hi]
int CountInRange(const double* a, const int size, const double lo, const double hi, int i)
{
    if (i >= size)
        return 0;
    return (a[i] >= lo && a[i] <= hi ? 1 : 0) + CountInRange(a, size, lo, hi, i + 1);
}

// повертає індекс першого максимального елемента;
// imax - індекс максимального серед уже переглянутих елементів a[0..i-1]
int IndexMax(const double* a, const int size, int i, int imax)
{
    if (i >= size)
        return imax;
    if (a[i] > a[imax])
        imax = i;
    return IndexMax(a, size, i + 1, imax);
}

// повертає суму елементів a[i..size-1]
double Sum(const double* a, const int size, int i)
{
    if (i >= size)
        return 0;
    return a[i] + Sum(a, size, i + 1);
}

// повертає суму елементів, розташованих після максимального елемента
double SumAfterMax(const double* a, const int size)
{
    return Sum(a, size, IndexMax(a, size, 1, 0) + 1);
}

// повертає індекс елемента з найбільшим модулем серед a[i], a[i+2], a[i+4], ...;
// k - індекс найбільшого за модулем серед уже переглянутих
int IndexMaxAbs(const double* a, const int size, int i, int k)
{
    if (i >= size)
        return k;
    if (fabs(a[i]) > fabs(a[k]))
        k = i;
    return IndexMaxAbs(a, size, i + 2, k);
}

// впорядковує за спаданням модулів елементи з парними індексами, починаючи з i
// (рекурсивне сортування вибором; інші елементи не рухаються)
void SortEvenByAbsDesc(double* a, const int size, int i)
{
    if (i < size)
    {
        int k = IndexMaxAbs(a, size, i + 2, i);
        double tmp = a[i];
        a[i] = a[k];
        a[k] = tmp;
        SortEvenByAbsDesc(a, size, i + 2);
    }
}
```

## Результати виконання програми

Програму скомпільовано та запущено у Visual Studio Community 2022 (конфігурація Debug | x64) командою **Debug → Start Debugging**. На рядку `return 0;` поставлено точку переривання, щоб вікно консолі з результатами залишалось відкритим. Вхідні дані: n = 12, A = −3, B = 5. Вони подаються з файлу [input.txt](input.txt) (у властивостях проекту: Debugging → Command Arguments: `< input.txt`), тому у вікні консолі видно лише підказки введення, без самих значень. Елементи масиву випадкові.

![Виконання програми у Visual Studio](screens/run.png)

**Рис. Виконання програми у Visual Studio 2022**

Перевірка результату зі скріншота:

- елементи з [−3; 5]: −0.98, −1.63, −1.17, 2.72, 2.75, 4.55, 2.29 → кількість **7**;
- максимальний елемент 7.58 останній (індекс **11**), після нього елементів немає, тому сума **0.00**;
- елементи з парними індексами −0.98, −8.27, 2.72, 5.47, −3.32, 2.29 після впорядкування за спаданням модулів: −8.27, 5.47, −3.32, 2.72, 2.29, −0.98; елементи з непарними індексами залишились на місцях.

## Посилання на git-репозиторій з проектом

[https://github.com/ostapturkiv317-creator/AP_labs/tree/master/Lab_6_4_r](https://github.com/ostapturkiv317-creator/AP_labs/tree/master/Lab_6_4_r)

## Unit-тест

Проект unit-тесту [UnitTest/UnitTest_6_4_r.cpp](UnitTest/UnitTest_6_4_r.cpp) (Native Unit Test Project) підключає файл програми директивою `#include "../Lab_6_4_r.cpp"`. Тести перевіряють `CountInRange`, `IndexMax` разом із `SumAfterMax` і `SortEvenByAbsDesc`: масив {1, 9, −5, 8, 3, 7, −8} після впорядкування має дорівнювати {−8, 9, −5, 8, 3, 7, 1}.

```cpp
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
```

![Test Explorer: усі тести пройдено](screens/tests.png)

**Рис. Результат запуску unit-тестів у вікні Test Explorer**

## Висновки

Я навчився працювати з динамічним масивом (new[] / delete[]) і реалізовувати його опрацювання рекурсивно: підрахунок, пошук максимуму, сума і сортування вибором по позиціях з кроком 2 виконуються без циклів. Межі діапазону [A; B] впорядковуються перед підрахунком, тому програма працює і при A > B. Результати перевірено вручну та unit-тестами.
