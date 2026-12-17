#include <iostream>
#include <cmath>
#include <iomanip>
#include <clocale>
#include <cstdlib>

using namespace std;

// Заданное уравнение F(x) = 3 * sin(sqrt(x)) + 0.35 * x - 3.8 = 0
double F(double x) {
    return 3.0 * sin(sqrt(x)) + 0.35 * x - 3.8;
}

// Функция решения уравнения методом половинного деления
// Уравнение передаётся через указатель на функцию double (*f)(double)
double solveBisection(double (*f)(double), double a, double b, double eps) {
    if (f(a) * f(b) >= 0.0) {
        cout << "Ошибка: на отрезке [" << a << "; " << b << "] нет корня или их чётное число." << endl;
        return 0.0;
    }

    int step = 0;
    double x0 = (a + b) / 2.0;

    cout << fixed << setprecision(6);

    while ((b - a) >= eps) {
        step++;
        x0 = (a + b) / 2.0;

        cout << "Шаг " << setw(2) << step << ": "
             << "a = " << a << ", "
             << "b = " << b << ", "
             << "x0 = " << x0 << ", "
             << "F(x0) = " << showpos << f(x0) << noshowpos << endl;

        if (f(x0) == 0.0) {
            break;
        } else if (f(a) * f(x0) < 0.0) {
            b = x0;
        } else {
            a = x0;
        }
    }

    return (a + b) / 2.0;
}

int main() {
    setlocale(LC_ALL, "Russian");

    double a = 2.0;
    double b = 3.0;
    double eps = 0.000001;

    cout << "Решение уравнения 3*sin(sqrt(x)) + 0.35*x - 3.8 = 0" << endl;
    cout << "Метод: половинного деления, отрезок [" << a << "; " << b << "], точность eps = " << eps << endl << endl;

    // Передаём функцию F по указателю
    double root = solveBisection(F, a, b, eps);

    cout << "\nПриближённый корень (6 знаков): " << fixed << setprecision(6) << root << endl;
    cout << "Округлённый корень (4 знака):   " << fixed << setprecision(4) << root << endl;
    cout << "Точное значение по варианту:   2.2985" << endl;

    system("pause");
    return 0;
}
