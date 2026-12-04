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
