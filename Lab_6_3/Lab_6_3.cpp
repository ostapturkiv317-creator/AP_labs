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
