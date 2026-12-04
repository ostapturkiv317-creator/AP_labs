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
