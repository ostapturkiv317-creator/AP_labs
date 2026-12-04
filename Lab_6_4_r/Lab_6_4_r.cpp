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
