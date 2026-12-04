// Lab_6_1_r.cpp
// Турків Остап Миколайович, група КН-2630б
// Лабораторна робота № 6.1 (рекурсивний спосіб)
// Пошук елементів одновимірного масиву ітераційним та рекурсивним способом.
// Варіант 33: масив b із 24 цілих елементів з діапазону [-15; 75];
// критерій - всі парні, крім додатних (тобто парні елементи, що <= 0).

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

void Create(int* b, const int size, const int Low, const int High, int i);
void Print(const int* b, const int size, int i);
bool IsMatch(const int x);
int Count(const int* b, const int size, int i);
int Sum(const int* b, const int size, int i);
void ReplaceWithZeros(int* b, const int size, int i);

int main()
{
    srand((unsigned)time(NULL));     // ініціалізація генератора випадкових чисел

    const int n = 24;                // кількість елементів масиву
    int b[n];

    const int Low = -15;             // діапазон значень елементів
    const int High = 75;

    Create(b, n, Low, High, 0);
    cout << "b = ";
    Print(b, n, 0);

    cout << "Count = " << Count(b, n, 0) << endl;
    cout << "Sum   = " << Sum(b, n, 0) << endl;

    ReplaceWithZeros(b, n, 0);
    cout << "b = ";
    Print(b, n, 0);

    return 0;
}

// заповнює масив випадковими числами з діапазону [Low; High], починаючи з індексу i
void Create(int* b, const int size, const int Low, const int High, int i)
{
    if (i < size)
    {
        b[i] = Low + rand() % (High - Low + 1);
        Create(b, size, Low, High, i + 1);
    }
}

// виводить масив у вигляді рядка, починаючи з індексу i
void Print(const int* b, const int size, int i)
{
    if (i < size)
    {
        cout << setw(4) << b[i];
        Print(b, size, i + 1);
    }
    else
        cout << endl;
}

// критерій варіанта: елемент парний і не додатний
bool IsMatch(const int x)
{
    return x % 2 == 0 && x <= 0;
}

// повертає кількість елементів з індексами від i до size-1, що задовольняють критерій
int Count(const int* b, const int size, int i)
{
    if (i >= size)
        return 0;
    return (IsMatch(b[i]) ? 1 : 0) + Count(b, size, i + 1);
}

// повертає суму елементів з індексами від i до size-1, що задовольняють критерій
int Sum(const int* b, const int size, int i)
{
    if (i >= size)
        return 0;
    return (IsMatch(b[i]) ? b[i] : 0) + Sum(b, size, i + 1);
}

// замінює нулями елементи, що задовольняють критерій, починаючи з індексу i
void ReplaceWithZeros(int* b, const int size, int i)
{
    if (i < size)
    {
        if (IsMatch(b[i]))
            b[i] = 0;
        ReplaceWithZeros(b, size, i + 1);
    }
}
