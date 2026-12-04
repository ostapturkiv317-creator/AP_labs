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
