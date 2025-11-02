#include <iostream>
#include <iomanip>
#include <windows.h>
#include <cmath>
using namespace std;

// рекурсивне введення масиву
void fill(double* a, int n, int i = 0) {
    if (i == n) return;
    cout << "a[" << i << "] = ";
    cin >> a[i];
    fill(a, n, i + 1);
}

// рекурсивний вивід масиву
void print(double* a, int n, int i = 0) {
    if (i == n) {
        cout << endl;
        return;
    }
    cout << setw(8) << fixed << setprecision(2) << a[i];
    print(a, n, i + 1);
}

// сума від’ємних елементів
double sumNegative(double* a, int n, int i = 0) {
    if (i == n) return 0;
    double s = (a[i] < 0) ? a[i] : 0;
    return s + sumNegative(a, n, i + 1);
}

// пошук мінімального
int findMin(double* a, int n, int i = 1, int minIndex = 0) {
    if (i == n) return minIndex;
    if (a[i] < a[minIndex]) minIndex = i;
    return findMin(a, n, i + 1, minIndex);
}

// пошук максимального
int findMax(double* a, int n, int i = 1, int maxIndex = 0) {
    if (i == n) return maxIndex;
    if (a[i] > a[maxIndex]) maxIndex = i;
    return findMax(a, n, i + 1, maxIndex);
}

// добуток між мінімальним і максимальним
double productBetween(double* a, int minI, int maxI) {
    if (minI > maxI) swap(minI, maxI);
    if (minI + 1 >= maxI) return 1; // між ними нічого
    double p = 1;
    for (int i = minI + 1; i < maxI; i++)
        p *= a[i];
    return p;
}

// рекурсивне сортування тільки парних елементів (просте)
bool isEven(double x) {
    return (int)x % 2 == 0;
}

void sortEven(double* a, int n, int i = 0) {
    if (i == n - 1) return;
    for (int j = i + 1; j < n; j++) {
        if (isEven(a[i]) && isEven(a[j]) && a[i] > a[j]) {
            double t = a[i];
            a[i] = a[j];
            a[j] = t;
        }
    }
    sortEven(a, n, i + 1);
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n;
    cout << "Введіть розмір масиву n: ";
    cin >> n;

    double* a = new double[n];
    fill(a, n);

    cout << "\nПочатковий масив:\n";
    print(a, n);

    double s = sumNegative(a, n);
    int minI = findMin(a, n);
    int maxI = findMax(a, n);
    double p = productBetween(a, minI, maxI);

    cout << "\nСума від’ємних елементів = " << s;
    cout << "\nДобуток між мінімальним і максимальним = " << p << endl;

    sortEven(a, n);
    cout << "\nМасив після сортування парних елементів:\n";
    print(a, n);

    delete[] a;
    return 0;
}

