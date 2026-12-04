// Lab_6_1.cpp
// Турків Остап Миколайович, група КН-2630б
// Лабораторна робота № 6.1 (ітераційний спосіб)
// Пошук елементів одновимірного масиву ітераційним та рекурсивним способом.
// Варіант 33: масив b із 24 цілих елементів з діапазону [-15; 75];
// критерій - всі парні, крім додатних (тобто парні елементи, що <= 0).

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

void Create(int* b, const int size, const int Low, const int High);
void Print(const int* b, const int size);
bool IsMatch(const int x);
int Count(const int* b, const int size);
int Sum(const int* b, const int size);
void ReplaceWithZeros(int* b, const int size);

int main()
{
    srand((unsigned)time(NULL));     // ініціалізація генератора випадкових чисел

    const int n = 24;                // кількість елементів масиву
    int b[n];

    const int Low = -15;             // діапазон значень елементів
    const int High = 75;

    Create(b, n, Low, High);
    cout << "b = ";
    Print(b, n);

    cout << "Count = " << Count(b, n) << endl;
    cout << "Sum   = " << Sum(b, n) << endl;

    ReplaceWithZeros(b, n);
    cout << "b = ";
    Print(b, n);

    return 0;
}

// заповнює масив випадковими числами з діапазону [Low; High]
void Create(int* b, const int size, const int Low, const int High)
{
    for (int i = 0; i < size; i++)
        b[i] = Low + rand() % (High - Low + 1);
}

// виводить масив у вигляді рядка
void Print(const int* b, const int size)
{
    for (int i = 0; i < size; i++)
        cout << setw(4) << b[i];
    cout << endl;
}

// критерій варіанта: елемент парний і не додатний
bool IsMatch(const int x)
{
    return x % 2 == 0 && x <= 0;
}

// повертає кількість елементів, що задовольняють критерій
int Count(const int* b, const int size)
{
    int k = 0;
    for (int i = 0; i < size; i++)
        if (IsMatch(b[i]))
            k++;
    return k;
}

// повертає суму елементів, що задовольняють критерій
int Sum(const int* b, const int size)
{
    int s = 0;
    for (int i = 0; i < size; i++)
        if (IsMatch(b[i]))
            s += b[i];
    return s;
}

// замінює нулями елементи, що задовольняють критерій
void ReplaceWithZeros(int* b, const int size)
{
    for (int i = 0; i < size; i++)
        if (IsMatch(b[i]))
            b[i] = 0;
}
