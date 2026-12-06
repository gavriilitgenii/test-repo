#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

const int MAX_M = 10;
const int MAX_N = 12;

// 1. Функция ввода размеров и элементов матрицы
void inputMatrix(double a[MAX_M][MAX_N], int& m, int& n) {
    cin >> m >> n;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> a[i][j];
        }
    }
}

// 2. Функция вычисления среднего геометрического модулей элементов строки
double calcRowGeomMean(const double row[MAX_N], int n) {
    double s = 0.0;
    for (int j = 0; j < n; ++j) {
        s += log(fabs(row[j]));
    }
    return exp(s / n);
}

// 3. Функция поиска элемента с максимальным отклонением от среднего геометрического
void findMaxDeviation(const double row[MAX_N], int n, double& maxElem, double& maxDiff) {
    double g = calcRowGeomMean(row, n);
    maxElem = row[0];
    maxDiff = fabs(maxElem - g);

    for (int j = 1; j < n; ++j) {
        double c = fabs(row[j] - g);
        if (c > maxDiff) {
            maxDiff = c;
            maxElem = row[j];
        }
    }
}

// 4. Функция вывода матрицы и результатов для каждой строки
void printResult(const double a[MAX_M][MAX_N], int m, int n) {
    for (int i = 0; i < m; ++i) {
        double d, r;
        findMaxDeviation(a[i], n, d, r);

        for (int j = 0; j < n; ++j) {
            cout << setw(10) << a[i][j] << " ";
        }
        cout << " | " << setw(10) << d << " " << setw(10) << r << "\n";
    }
}

int main() {
    int m, n;
    double a[MAX_M][MAX_N];

    inputMatrix(a, m, n);
    printResult(a, m, n);

    return 0;
}
