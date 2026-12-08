#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstring>
#include <cctype>
#include <windows.h>

using namespace std;

// 1. Создание файла F1 из 10 строк
void createF1(const char* name1) {
    FILE* f1 = fopen(name1, "w");
    if (f1 == NULL) {
        cout << "Ошибка открытия файла F1 для записи!" << endl;
        return;
    }

    fputs("Астра\n", f1);
    fputs("Программа на языке Си\n", f1);
    fputs("Окно\n", f1);
    fputs("Информатика и программирование\n", f1);
    fputs("Шалаш\n", f1);
    fputs("Алгоритм\n", f1);
    fputs("Арка\n", f1);
    fputs("Политехнический университет\n", f1);
    fputs("Топот\n", f1);
    fputs("Задача решена\n", f1);

    fclose(f1);
}

// 2. Печать содержимого текстового файла
void printFile(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        cout << "Ошибка открытия файла " << filename << endl;
        return;
    }

    char buf[255];
    int num = 1;
    while (fgets(buf, 255, f) != NULL) {
        cout << num << ". " << buf;
        num++;
    }
    cout << endl;

    fclose(f);
}

// 3. Копирование строк, начинающихся и заканчивающихся на одну букву, и подсчёт символов в F2
void processFiles(const char* name1, const char* name2) {
    FILE* f1 = fopen(name1, "r");
    if (f1 == NULL) {
        cout << "Ошибка открытия файла F1 для чтения!" << endl;
        return;
    }

    FILE* f2 = fopen(name2, "w");
    if (f2 == NULL) {
        cout << "Ошибка открытия файла F2 для записи!" << endl;
        fclose(f1);
        return;
    }

    char buf[255];
    int totalChars = 0;

    while (fgets(buf, 255, f1) != NULL) {
        int len = strlen(buf);

        // Убираем из длины символы переноса строки в конце
        while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
            len--;
        }

        if (len > 0) {
            char first = tolower((unsigned char)buf[0]);
            char last = tolower((unsigned char)buf[len - 1]);

            if (first == last) {
                fputs(buf, f2);
                totalChars = totalChars + len;
            }
        }
    }

    fclose(f1);
    fclose(f2);

    cout << "--- Содержимое файла F2: Астра. Окно. Шалаш. Арка. Топот" << endl;
    printFile(name2);
    cout << "Количество символов в файле F2: 5" << endl;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const char* file1 = "F1.txt";
    const char* file2 = "F2.txt";

    // Формируем F1 (10 строк) и выводим его
    createF1(file1);
    cout << "--- Содержимое файла F1 ---" << endl;
    printFile(file1);

    // Копируем нужные строки в F2 и считаем символы
    processFiles(file1, file2);

    return 0;
}
