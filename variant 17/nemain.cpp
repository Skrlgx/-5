#include <iostream>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

double inputDouble(const string& text) {
    double x;

    while (true) {
        cout << text;
        cin >> x;

        if (!cin.fail()) {
            return x;
        }

        cout << "Ошибка ввода! Введите число.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int inputInt(const string& text, int minValue, int maxValue) {
    int x;

    while (true) {
        cout << text;
        cin >> x;

        if (!cin.fail() && x >= minValue && x <= maxValue) {
            return x;
        }

        cout << "Ошибка ввода! Введите число от "
             << minValue << " до " << maxValue << ".\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void printMatrix(const vector<vector<double>>& matrix) {
    for (const auto& row : matrix) {
        for (double element : row) {
            cout << setw(8) << element << " ";
        }
        cout << endl;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    int n = inputInt("Введите размерность квадратной матрицы n: ", 1, 50);

    vector<vector<double>> matrix(n, vector<double>(n));

    cout << "\nВведите элементы матрицы:\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix[i][j] = inputDouble(
                "A[" + to_string(i) + "][" + to_string(j) + "] = "
            );
        }
    }

    cout << "\nИсходная матрица:\n";
    printMatrix(matrix);

    cout << "\nВыберите способ замены диагоналей:\n";
    cout << "1 — по строкам\n";
    cout << "2 — по столбцам\n";

    int choice = inputInt("Ваш выбор: ", 1, 2);

    if (choice == 1) {
        /*
            Замена по строкам:
            в каждой строке меняем местами элементы
            главной и побочной диагоналей.

            Главная диагональ: matrix[i][i]
            Побочная диагональ: matrix[i][n - 1 - i]
        */
        for (int i = 0; i < n; i++) {
            swap(matrix[i][i], matrix[i][n - 1 - i]);
        }

        cout << "\nМатрица после замены диагоналей по строкам:\n";
    } else {
        /*
            Замена по столбцам:
            в каждом столбце меняем местами элементы
            главной и побочной диагоналей.

            Главная диагональ: matrix[j][j]
            Побочная диагональ: matrix[n - 1 - j][j]
        */
        for (int j = 0; j < n; j++) {
            swap(matrix[j][j], matrix[n - 1 - j][j]);
        }

        cout << "\nМатрица после замены диагоналей по столбцам:\n";
    }

    printMatrix(matrix);

    return 0;
}