#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <cmath>

using namespace std;

// ===================== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ =====================

int inputInt(const string& text, int minValue, int maxValue) {
    int x;

    while (true) {
        cout << text;
        cin >> x;

        if (!cin.fail() && x >= minValue && x <= maxValue) {
            return x;
        }

        cout << "Ошибка ввода! Введите целое число от "
             << minValue << " до " << maxValue << ".\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double inputDouble(const string& text) {
    double x;

    while (true) {
        cout << text;
        cin >> x;

        if (!cin.fail()) {
            return x;
        }

        cout << "Ошибка ввода! Введите вещественное число.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void printMatrix(const vector<vector<double>>& a) {
    for (const auto& row : a) {
        for (double x : row) {
            cout << setw(10) << x << " ";
        }
        cout << endl;
    }
}

void printIntMatrix(const vector<vector<int>>& a) {
    for (const auto& row : a) {
        for (int x : row) {
            cout << setw(5) << x << " ";
        }
        cout << endl;
    }
}

// ===================== ЗАДАНИЕ 1 =====================
// Дана вещественная матрица размера n*m.
// Расположить все элементы матрицы по убыванию.
// Копалов Никитос)

void task1() {
    cout << "\n========== Задание 1 ==========\n";
    cout << "Расположить все элементы вещественной матрицы по убыванию.\n\n";

    int n = inputInt("Введите количество строк n: ", 1, 50);
    int m = inputInt("Введите количество столбцов m: ", 1, 50);

    vector<vector<double>> a(n, vector<double>(m));
    vector<double> elements;

    cout << "\nВведите элементы матрицы:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            a[i][j] = inputDouble("A[" + to_string(i) + "][" + to_string(j) + "] = ");
            elements.push_back(a[i][j]);
        }
    }

    cout << "\nИсходная матрица:\n";
    printMatrix(a);

    sort(elements.begin(), elements.end(), greater<double>());

    int k = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            a[i][j] = elements[k++];
        }
    }

    cout << "\nМатрица после сортировки всех элементов по убыванию:\n";
    printMatrix(a);
}

// ===================== ЗАДАНИЕ 2 =====================
// Дана вещественная квадратная матрица порядка n.
// Поменять местами элементы главной и побочной диагоналей:
// - по строкам;
// - по столбцам.

void task2() {
    cout << "\n========== Задание 2 ==========\n";
    cout << "Поменять местами элементы главной и побочной диагоналей.\n\n";

    int n = inputInt("Введите порядок квадратной матрицы n: ", 1, 50);

    vector<vector<double>> a(n, vector<double>(n));

    cout << "\nВведите элементы матрицы:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            a[i][j] = inputDouble("A[" + to_string(i) + "][" + to_string(j) + "] = ");
        }
    }

    cout << "\nИсходная матрица:\n";
    printMatrix(a);

    cout << "\nВыберите способ перестановки:\n";
    cout << "1 — по строкам\n";
    cout << "2 — по столбцам\n";

    int choice = inputInt("Ваш выбор: ", 1, 2);

    if (choice == 1) {
        // Перестановка по строкам:
        // в каждой строке меняем элементы главной и побочной диагоналей
        for (int i = 0; i < n; i++) {
            swap(a[i][i], a[i][n - 1 - i]);
        }

        cout << "\nМатрица после замены диагоналей по строкам:\n";
    } else {
        // Перестановка по столбцам:
        // в каждом столбце меняем элементы главной и побочной диагоналей
        for (int j = 0; j < n; j++) {
            swap(a[j][j], a[n - 1 - j][j]);
        }

        cout << "\nМатрица после замены диагоналей по столбцам:\n";
    }

    printMatrix(a);
}

// ===================== ЗАДАНИЕ 3 =====================
// Студент посещает лекции, представленные в виде двумерного массива.
// Нужно проанализировать посещения и выделить самые сложные предметы.
//
// Будем считать:
// строки — недели / занятия;
// столбцы — предметы;
// 1 — студент посетил лекцию;
// 0 — студент пропустил лекцию.
//
// Самые сложные предметы — предметы с минимальной посещаемостью.

void task3() {
    cout << "\n========== Задание 3 ==========\n";
    cout << "Анализ посещаемости студента и поиск самых сложных предметов.\n\n";

    int lessons = inputInt("Введите количество занятий / недель: ", 1, 100);
    int subjects = inputInt("Введите количество предметов: ", 1, 50);

    vector<vector<int>> attendance(lessons, vector<int>(subjects));

    cout << "\nВведите посещаемость:\n";
    cout << "1 — лекция посещена, 0 — лекция пропущена.\n\n";

    for (int i = 0; i < lessons; i++) {
        cout << "Занятие / неделя " << i + 1 << ":\n";

        for (int j = 0; j < subjects; j++) {
            attendance[i][j] = inputInt(
                "Предмет " + to_string(j + 1) + ": ",
                0,
                1
            );
        }
    }

    cout << "\nТаблица посещаемости:\n";
    printIntMatrix(attendance);

    vector<int> visits(subjects, 0);

    for (int j = 0; j < subjects; j++) {
        for (int i = 0; i < lessons; i++) {
            visits[j] += attendance[i][j];
        }
    }

    int minVisits = visits[0];

    for (int j = 1; j < subjects; j++) {
        if (visits[j] < minVisits) {
            minVisits = visits[j];
        }
    }

    cout << "\nАнализ посещаемости по предметам:\n";

    for (int j = 0; j < subjects; j++) {
        double percent = static_cast<double>(visits[j]) / lessons * 100.0;

        cout << "Предмет " << j + 1
             << ": посещено " << visits[j]
             << " из " << lessons
             << " лекций, посещаемость = "
             << fixed << setprecision(2) << percent << "%\n";
    }

    cout << "\nСамые сложные предметы, то есть предметы с минимальной посещаемостью:\n";

    for (int j = 0; j < subjects; j++) {
        if (visits[j] == minVisits) {
            cout << "Предмет " << j + 1
                 << " — посещено " << visits[j]
                 << " из " << lessons << " лекций.\n";
        }
    }
}

// ===================== ГЛАВНОЕ МЕНЮ =====================

int main() {
    setlocale(LC_ALL, "Russian");

    int choice;

    do {
        cout << "\n========================================\n";
        cout << "              ВАРИАНТ 17\n";
        cout << "========================================\n";
        cout << "1 — Задание 1\n";
        cout << "2 — Задание 2\n";
        cout << "3 — Задание 3\n";
        cout << "0 — Выход\n";

        choice = inputInt("Выберите пункт меню: ", 0, 3);

        switch (choice) {
            case 1:
                task1();
                break;

            case 2:
                task2();
                break;

            case 3:
                task3();
                break;

            case 0:
                cout << "\nВыход из программы.\n";
                break;
        }

    } while (choice != 0);

    return 0;
}