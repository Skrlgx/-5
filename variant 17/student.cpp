#include <iostream>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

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

void printMatrix(const vector<vector<int>>& matrix) {
    for (const auto& row : matrix) {
        for (int element : row) {
            cout << setw(5) << element << " ";
        }
        cout << endl;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "Анализ посещаемости студента\n\n";

    int lessons = inputInt("Введите количество лекций: ", 1, 100);
    int subjects = inputInt("Введите количество предметов: ", 1, 50);

    vector<vector<int>> attendance(lessons, vector<int>(subjects));

    cout << "\nВведите посещаемость студента:\n";
    cout << "1 — лекция посещена, 0 — лекция пропущена\n\n";

    for (int i = 0; i < lessons; i++) {
        cout << "Лекция " << i + 1 << ":\n";

        for (int j = 0; j < subjects; j++) {
            attendance[i][j] = inputInt(
                "Предмет " + to_string(j + 1) + ": ",
                0,
                1
            );
        }
    }

    cout << "\nТаблица посещаемости:\n";
    printMatrix(attendance);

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

    cout << "\nАнализ по предметам:\n";

    for (int j = 0; j < subjects; j++) {
        double percent = static_cast<double>(visits[j]) / lessons * 100.0;

        cout << "Предмет " << j + 1
             << ": посещено " << visits[j]
             << " из " << lessons
             << ", посещаемость = "
             << fixed << setprecision(2) << percent << "%\n";
    }

    cout << "\nСамые сложные предметы:\n";
    cout << "Это предметы с самой низкой посещаемостью.\n\n";

    for (int j = 0; j < subjects; j++) {
        if (visits[j] == minVisits) {
            cout << "Предмет " << j + 1
                 << " — посещено " << visits[j]
                 << " из " << lessons << " лекций.\n";
        }
    }

    return 0;
}