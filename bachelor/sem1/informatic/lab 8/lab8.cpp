#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <windows.h>

using namespace std;

// Структура "Государство"
struct State {
    char name[50];
    char capital[50];
    int population;
    double area;
};

// 1. Функция формирования двоичного файла
void createFile(const char* filename) {
    FILE* f = fopen(filename, "wb");
    if (f == NULL) {
        cout << "Ошибка открытия файла для записи!" << endl;
        return;
    }

    int n;
    cout << "Введите количество государств: ";
    cin >> n;

    State s;
    for (int i = 0; i < n; i++) {
        cout << "\nГосударство №" << i + 1 << ":" << endl;
        cout << "Название (одним словом): ";
        cin >> s.name;
        cout << "Столица (одним словом): ";
        cin >> s.capital;
        cout << "Численность населения: ";
        cin >> s.population;
        cout << "Занимаемая площадь: ";
        cin >> s.area;

        if (fwrite(&s, sizeof(State), 1, f) != 1) {
            cout << "Ошибка записи в файл!" << endl;
            fclose(f);
            return;
        }
    }

    fclose(f);
}

// 2. Функция печати содержимого файла
void printFile(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (f == NULL) {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return;
    }

    State s;
    int num = 1;
    cout << "\n--- Содержимое файла ---" << endl;
    while (fread(&s, sizeof(State), 1, f) == 1) {
        cout << num << ". " << s.name
             << " | Столица: " << s.capital
             << " | Население: " << s.population
             << " | Площадь: " << s.area << endl;
        num++;
    }
    if (num == 1) {
        cout << "Файл пуст." << endl;
    }
    cout << "------------------------" << endl;

    fclose(f);
}

// 3. Функция удаления государств, у которых население меньше заданного
void deleteSmallStates(const char* filename, int minPop) {
    FILE* f = fopen(filename, "rb");
    if (f == NULL) {
        cout << "Ошибка открытия исходного файла!" << endl;
        return;
    }

    FILE* temp = fopen("temp.dat", "wb");
    if (temp == NULL) {
        cout << "Ошибка создания временного файла!" << endl;
        fclose(f);
        return;
    }

    State s;
    while (fread(&s, sizeof(State), 1, f) == 1) {
        // Оставляем только те государства, где население >= minPop
        if (s.population >= minPop) {
            if (fwrite(&s, sizeof(State), 1, temp) != 1) {
                cout << "Ошибка записи во временный файл!" << endl;
                fclose(f);
                fclose(temp);
                return;
            }
        }
    }

    fclose(f);
    fclose(temp);

    remove(filename);
    rename("temp.dat", filename);
}

// 4. Функция добавления элемента после элемента с указанным номером
void addStateAfter(const char* filename, int targetNum) {
    FILE* f = fopen(filename, "rb");
    if (f == NULL) {
        cout << "Ошибка открытия исходного файла!" << endl;
        return;
    }

    FILE* temp = fopen("temp.dat", "wb");
    if (temp == NULL) {
        cout << "Ошибка создания временного файла!" << endl;
        fclose(f);
        return;
    }

    State newState;
    cout << "\nВведите данные нового государства для добавления:" << endl;
    cout << "Название (одним словом): ";
    cin >> newState.name;
    cout << "Столица (одним словом): ";
    cin >> newState.capital;
    cout << "Численность населения: ";
    cin >> newState.population;
    cout << "Занимаемая площадь: ";
    cin >> newState.area;

    State s;
    int num = 1;
    int added = 0;

    while (fread(&s, sizeof(State), 1, f) == 1) {
        fwrite(&s, sizeof(State), 1, temp);
        if (num == targetNum) {
            fwrite(&newState, sizeof(State), 1, temp);
            added = 1;
        }
        num++;
    }

    if (added == 0) {
        cout << "Элемент с номером " << targetNum << " не найден, добавление не выполнено." << endl;
    }

    fclose(f);
    fclose(temp);

    remove(filename);
    rename("temp.dat", filename);
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const char* filename = "states.dat";

    // 1. Формирование и печать файла
    createFile(filename);
    printFile(filename);

    // 2. Удаление элементов с численностью меньше заданной
    int minPop;
    cout << "\nВведите минимальную численность населения для удаления: ";
    cin >> minPop;
    deleteSmallStates(filename, minPop);
    printFile(filename);

    // 3. Добавление элемента после указанного номера
    int targetNum;
    cout << "\nВведите номер элемента, после которого добавить новый: ";
    cin >> targetNum;
    addStateAfter(filename, targetNum);
    printFile(filename);

    return 0;
}
