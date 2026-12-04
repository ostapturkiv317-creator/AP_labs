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
