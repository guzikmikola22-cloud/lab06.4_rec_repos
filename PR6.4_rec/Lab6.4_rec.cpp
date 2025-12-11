#include <iostream>
#include <iomanip>
#include <cmath>
#include <ctime>

using namespace std;

// Прототипи рекурсивних функцій
void CreateRec(double* a, int n, int i);
void PrintRec(double* a, int n, int i);

// Функції для завдання 1.1 (Кількість > C)
int CountGreaterRec(double* a, int n, int i, double C);

// Функції для завдання 1.2 (Добуток після Max Mod)
void FindMaxModIndexRec(double* a, int n, int i, int& maxIdx);
double ProductRec(double* a, int n, int i);
double GetProductAfterMaxModTask(double* a, int n);

// Функції для завдання 2 (Трансформація: від'ємні -> додатні)
void CopyNegativesRec(double* src, double* dest, int n, int i, int& destIdx);
void CopyPositivesRec(double* src, double* dest, int n, int i, int& destIdx);
void CopyBackRec(double* dest, double* src, int n, int i);
void TransformTask(double* a, int n);

int main() {
    srand((unsigned)time(NULL));

    int n;
    double C;
    cout << "Enter array size n: ";
    cin >> n;
    cout << "Enter parameter C: ";
    cin >> C;

    if (n <= 0) return 1;

    double* a = new double[n];

    // 1. Формування (рекурсивно)
    CreateRec(a, n, 0);

    cout << "Original array:" << endl;
    PrintRec(a, n, 0);
    cout << endl;

    // 1.1. Кількість елементів > С
    int count = CountGreaterRec(a, n, 0, C);
    cout << "Count of elements > " << C << ": " << count << endl;

    // 1.2. Добуток після максимального за модулем
    // (Для наочності виведемо сам макс. елемент, знайдений рекурсивно)
    int maxIdx = 0;
    FindMaxModIndexRec(a, n, 1, maxIdx);
    cout << "Max Modulus Element: " << a[maxIdx] << " (Index: " << maxIdx << ")" << endl;

    double product = GetProductAfterMaxModTask(a, n);
    cout << "Product after max modulus: " << product << endl;

    // 2. Трансформація
    TransformTask(a, n);

    cout << "Modified array (Negatives first):" << endl;
    PrintRec(a, n, 0);
    cout << endl;

    delete[] a;
    return 0;
}

// Рекурсивне створення
void CreateRec(double* a, int n, int i) {
    if (i >= n) return;
    a[i] = -10.0 + (rand() % 2000) / 100.0;
    CreateRec(a, n, i + 1);
}

// Рекурсивний вивід
void PrintRec(double* a, int n, int i) {
    if (i >= n) return;
    cout << setw(8) << setprecision(2) << fixed << a[i];
    PrintRec(a, n, i + 1);
}

// Рекурсивний підрахунок кількості > C
int CountGreaterRec(double* a, int n, int i, double C) {
    if (i >= n) return 0;
    int k = (a[i] > C) ? 1 : 0;
    return k + CountGreaterRec(a, n, i + 1, C);
}

// Рекурсивний пошук індексу максимального за модулем
void FindMaxModIndexRec(double* a, int n, int i, int& maxIdx) {
    if (i >= n) return;
    if (abs(a[i]) > abs(a[maxIdx])) {
        maxIdx = i;
    }
    FindMaxModIndexRec(a, n, i + 1, maxIdx);
}

// Рекурсивний добуток елементів (від i до кінця)
double ProductRec(double* a, int n, int i) {
    if (i >= n) return 1.0;
    return a[i] * ProductRec(a, n, i + 1);
}

// Обгортка для завдання з добутком
double GetProductAfterMaxModTask(double* a, int n) {
    int maxIdx = 0;
    FindMaxModIndexRec(a, n, 1, maxIdx);

    // Якщо елемент останній, добуток дорівнює 0 (або 1, залежить від інтерпретації, зазвичай 0, бо елементів немає)
    if (maxIdx >= n - 1) return 0.0;

    return ProductRec(a, n, maxIdx + 1);
}

// --- Функції для трансформації ---

// Копіює від'ємні
void CopyNegativesRec(double* src, double* dest, int n, int i, int& destIdx) {
    if (i >= n) return;
    if (src[i] < 0) {
        dest[destIdx++] = src[i];
    }
    CopyNegativesRec(src, dest, n, i + 1, destIdx);
}

// Копіює додатні (і нуль)
void CopyPositivesRec(double* src, double* dest, int n, int i, int& destIdx) {
    if (i >= n) return;
    if (src[i] >= 0) {
        dest[destIdx++] = src[i];
    }
    CopyPositivesRec(src, dest, n, i + 1, destIdx);
}

// Копіює з тимчасового назад в основний
void CopyBackRec(double* dest, double* src, int n, int i) {
    if (i >= n) return;
    dest[i] = src[i];
    CopyBackRec(dest, src, n, i + 1);
}

// Обгортка для трансформації
void TransformTask(double* a, int n) {
    double* temp = new double[n];
    int destIdx = 0;

    // 1. Спочатку від'ємні
    CopyNegativesRec(a, temp, n, 0, destIdx);
    // 2. Потім додатні
    CopyPositivesRec(a, temp, n, 0, destIdx);
    // 3. Повертаємо назад
    CopyBackRec(a, temp, n, 0);

    delete[] temp;
}