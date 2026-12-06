#include <iostream>
#include <iomanip>

using namespace std;

const int MAX_M = 10;
const int MAX_N = 12;

// 1. Функция ввода размеров и элементов матрицы
void inputMatrix(double g[MAX_M][MAX_N], int& m, int& n) {
    cin >> m >> n;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> g[i][j];
        }
    }
}

// 2. Функция поиска индекса максимального элемента в строке
int findMaxIndex(const double row[MAX_N], int n) {
    int maxIdx = 0;
    for (int j = 1; j < n; ++j) {
        if (row[j] > row[maxIdx]) {
            maxIdx = j;
        }
    }
    return maxIdx;
}

// 3. Функция вычисления сумм элементов до и после максимального элемента строки
void calcSumsAroundMax(const double row[MAX_N], int n, int& maxCol, double& sumBefore, double& sumAfter) {
    int maxIdx = findMaxIndex(row, n);
    maxCol = maxIdx + 1; // номер столбца (нумерация с 1 для вывода пользователю)
    sumBefore = 0.0;
    sumAfter = 0.0;

    for (int j = 0; j < maxIdx; ++j) {
        sumBefore += row[j];
    }
    for (int j = maxIdx + 1; j < n; ++j) {
        sumAfter += row[j];
    }
}

// 4. Функция вывода матрицы, номера столбца максимума и найденных сумм
void printResult(const double g[MAX_M][MAX_N], int m, int n) {
    for (int i = 0; i < m; ++i) {
        int maxCol;
        double sumBefore, sumAfter;
        calcSumsAroundMax(g[i], n, maxCol, sumBefore, sumAfter);

        for (int j = 0; j < n; ++j) {
            cout << setw(10) << g[i][j] << " ";
        }
        cout << " | " << setw(4) << maxCol
             << " " << setw(10) << sumBefore
             << " " << setw(10) << sumAfter << "\n";
    }
}

int main() {
    int m, n;
    double g[MAX_M][MAX_N];

    inputMatrix(g, m, n);
    printResult(g, m, n);

    return 0;
}
