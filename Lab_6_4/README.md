# ЗВІТ

про виконання лабораторної роботи № 6.4 (ітераційний спосіб)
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

Завдання виконано двома окремими проектами: ітераційним (**Lab_6_4**) і рекурсивним ([Lab_6_4_r](../Lab_6_4_r/README.md)). Цей звіт — для ітераційного способу.

## Структурна схема програми

```mermaid
flowchart TD
    M["main()"] --> C["Create(a, size, Low, High)"]
    M --> P["Print(a, size)"]
    M --> K["CountInRange(a, size, A, B)"]
    M --> X["IndexMax(a, size)"]
    M --> SA["SumAfterMax(a, size)"]
    SA --> X
    M --> O["SortEvenByAbsDesc(a, size)"]
```

Призначення функцій:

- масив створюється динамічно: `double* a = new double[n]`, а в кінці програми знищується: `delete[] a`;
- `Create` заповнює масив випадковими дійсними числами з [−10; 10] з кроком 0.01;
- `CountInRange` рахує елементи з діапазону [A; B] (межі включно; якщо A > B, межі міняються місцями);
- `IndexMax` повертає індекс першого максимального елемента, `SumAfterMax` — суму елементів після нього;
- `SortEvenByAbsDesc` — сортування вибором лише по позиціях 0, 2, 4, …: на кожному кроці елемент з найбільшим модулем серед a[i], a[i+2], … міняється місцями з a[i]; елементи з непарними індексами не рухаються.

## Текст програми

Файл [Lab_6_4.cpp](Lab_6_4.cpp):

```cpp
// Lab_6_4.cpp
// Турків Остап Миколайович, група КН-2630б
// Лабораторна робота № 6.4 (ітераційний спосіб)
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

void Create(double* a, const int size, const double Low, const double High);
void Print(const double* a, const int size);
int CountInRange(const double* a, const int size, const double A, const double B);
int IndexMax(const double* a, const int size);
double SumAfterMax(const double* a, const int size);
void SortEvenByAbsDesc(double* a, const int size);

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

    Create(a, n, -10.0, 10.0);
    cout << endl << "a = ";
    Print(a, n);

    cout << "Count in [A; B] = " << CountInRange(a, n, A, B) << endl;
    cout << "Index of max    = " << IndexMax(a, n) << endl;
    cout << "Sum after max   = " << SumAfterMax(a, n) << endl;

    SortEvenByAbsDesc(a, n);
    cout << "a = ";
    Print(a, n);

    delete[] a;                      // знищення динамічного масиву
    return 0;
}

// заповнює масив випадковими дійсними числами з діапазону [Low; High] (з кроком 0.01)
void Create(double* a, const int size, const double Low, const double High)
{
    const int steps = (int)((High - Low) * 100);
    for (int i = 0; i < size; i++)
        a[i] = Low + (rand() % (steps + 1)) / 100.0;
}

// виводить масив у вигляді рядка
void Print(const double* a, const int size)
{
    cout << fixed << setprecision(2);
    for (int i = 0; i < size; i++)
        cout << setw(7) << a[i];
    cout << endl;
}

// повертає кількість елементів, що лежать в діапазоні від A до B (межі включно)
int CountInRange(const double* a, const int size, const double A, const double B)
{
    const double lo = A < B ? A : B;
    const double hi = A < B ? B : A;
    int k = 0;
    for (int i = 0; i < size; i++)
        if (a[i] >= lo && a[i] <= hi)
            k++;
    return k;
}

// повертає індекс першого максимального елемента масиву
int IndexMax(const double* a, const int size)
{
    int imax = 0;
    for (int i = 1; i < size; i++)
        if (a[i] > a[imax])
            imax = i;
    return imax;
}

// повертає суму елементів, розташованих після максимального елемента
double SumAfterMax(const double* a, const int size)
{
    double s = 0;
    for (int i = IndexMax(a, size) + 1; i < size; i++)
        s += a[i];
    return s;
}

// впорядковує елементи з парними індексами за спаданням модулів
// (сортування вибором лише по позиціях 0, 2, 4, ...; інші елементи не рухаються)
void SortEvenByAbsDesc(double* a, const int size)
{
    for (int i = 0; i < size; i += 2)
    {
        int k = i;                          // позиція елемента з найбільшим модулем
        for (int j = i + 2; j < size; j += 2)
            if (fabs(a[j]) > fabs(a[k]))
                k = j;
        double tmp = a[i];
        a[i] = a[k];
        a[k] = tmp;
    }
}
```

## Результати виконання програми

Програму скомпільовано та запущено у Visual Studio Community 2022 (конфігурація Debug | x64) командою **Debug → Start Debugging**. На рядку `return 0;` поставлено точку переривання, щоб вікно консолі з результатами залишалось відкритим. Вхідні дані: n = 12, A = −3, B = 5. Вони подаються з файлу [input.txt](input.txt) (у властивостях проекту: Debugging → Command Arguments: `< input.txt`), тому у вікні консолі видно лише підказки введення, без самих значень. Елементи масиву випадкові.

![Виконання програми у Visual Studio](screens/run.png)

**Рис. Виконання програми у Visual Studio 2022**

Перевірка результату зі скріншота:

- елементи з [−3; 5]: −0.58, −2.45, 1.09, −1.62, −1.04 → кількість **5**;
- максимальний елемент 7.95 має індекс **5**; після нього: −4.01 − 0.58 − 2.45 + 1.09 − 1.62 − 1.04 = **−8.61**;
- елементи з парними індексами −3.10, −3.59, −8.08, −4.01, −2.45, −1.62 після впорядкування за спаданням модулів: −8.08, −4.01, −3.59, −3.10, −2.45, −1.62; елементи з непарними індексами залишились на місцях.

## Посилання на git-репозиторій з проектом

[https://github.com/ostapturkiv317-creator/AP_labs/tree/master/Lab_6_4](https://github.com/ostapturkiv317-creator/AP_labs/tree/master/Lab_6_4)

## Unit-тест

Проект unit-тесту [UnitTest/UnitTest_6_4.cpp](UnitTest/UnitTest_6_4.cpp) (Native Unit Test Project) підключає файл програми директивою `#include "../Lab_6_4.cpp"`. Тести перевіряють `CountInRange`, `IndexMax` разом із `SumAfterMax` і `SortEvenByAbsDesc`: масив {1, 9, −5, 8, 3, 7, −8} після впорядкування має дорівнювати {−8, 9, −5, 8, 3, 7, 1}.

```cpp
// UnitTest_6_4.cpp
// Турків Остап Миколайович, група КН-2630б
// Unit-тест до Лабораторної роботи № 6.4 (ітераційний спосіб).

#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_6_4.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest64
{
    TEST_CLASS(UnitTest64)
    {
    public:

        // у діапазоні [-1; 3] лежать 1.5, 3.0, 0.0
        TEST_METHOD(TestCountInRange)
        {
            double a[] = { 1.5, -2.0, 3.0, 7.0, 0.0 };
            Assert::AreEqual(3, CountInRange(a, 5, -1.0, 3.0));
        }

        // максимальний елемент 5.0 (індекс 1), після нього: 2.0 + (-1.0) = 1.0
        TEST_METHOD(TestSumAfterMax)
        {
            double a[] = { 1.0, 5.0, 2.0, -1.0 };
            Assert::AreEqual(1, IndexMax(a, 4));
            Assert::AreEqual(1.0, SumAfterMax(a, 4), 1e-12);
        }

        // парні позиції (0, 2, 4, 6) впорядковуються за спаданням модулів,
        // елементи на непарних позиціях лишаються на місці
        TEST_METHOD(TestSortEvenByAbsDesc)
        {
            double a[] = { 1.0, 9.0, -5.0, 8.0, 3.0, 7.0, -8.0 };
            double expected[] = { -8.0, 9.0, -5.0, 8.0, 3.0, 7.0, 1.0 };
            SortEvenByAbsDesc(a, 7);
            for (int i = 0; i < 7; i++)
                Assert::AreEqual(expected[i], a[i], 1e-12);
        }
    };
}
```

![Test Explorer: усі тести пройдено](screens/tests.png)

**Рис. Результат запуску unit-тестів у вікні Test Explorer**

## Висновки

Я навчився створювати динамічний масив оператором new[] і звільняти пам'ять оператором delete[], а розмір масиву n задавати під час виконання програми. Реалізовано підрахунок елементів з діапазону, суму після максимального елемента і часткове впорядкування: сортування вибором лише по елементах з парними індексами, без зміни решти масиву. Результати перевірено вручну та unit-тестами.
