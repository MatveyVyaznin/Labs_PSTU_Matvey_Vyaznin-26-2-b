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

// Функция решения уравнения методом простых итераций: x_n = x_{n-1} + lambda * F(x_{n-1})
// Уравнение F(x) передаётся через указатель на функцию double (*f)(double)
double solveIteration(double (*f)(double), double x0, double lambda, double eps) {
    int step = 0;
    double x_prev = x0;
    double x_next = x0;

    cout << fixed << setprecision(6);

    while (true) {
        step++;
        x_next = x_prev + lambda * f(x_prev);
        double diff = fabs(x_next - x_prev);

        cout << "Шаг " << setw(2) << step << ": "
             << "x_prev = " << x_prev << ", "
             << "x_next = " << x_next << ", "
             << "|x_next - x_prev| = " << diff << ", "
             << "F(x_next) = " << showpos << f(x_next) << noshowpos << endl;

        if (diff < eps) {
            break;
        }

        if (step > 1000) {
            cout << "Превышено максимальное число итераций." << endl;
            break;
        }

        x_prev = x_next;
    }

    return x_next;
}

int main() {
    setlocale(LC_ALL, "Russian");

    double a = 2.0;
    double b = 3.0;
    double x0 = (a + b) / 2.0; // Начальное приближение x0 = 2.5
    double lambda = -2.0;      // Параметр сходимости (|1 + lambda * F'(x)| < 1 на [2; 3])
    double eps = 0.000001;

    cout << "Решение уравнения 3*sin(sqrt(x)) + 0.35*x - 3.8 = 0" << endl;
    cout << "Метод: простых итераций, отрезок [" << a << "; " << b << "], точность eps = " << eps << endl;
    cout << fixed << setprecision(6);
    cout << "Начальное приближение: x0 = " << x0 << ", параметр lambda = " << lambda << endl << endl;

    // Передаём функцию F по указателю
    double root = solveIteration(F, x0, lambda, eps);

    cout << "\nПриближённый корень (6 знаков): " << fixed << setprecision(6) << root << endl;
    cout << "Округлённый корень (4 знака):   " << fixed << setprecision(4) << root << endl;
    cout << "Точное значение по варианту:   2.2985" << endl;

    system("pause");
    return 0;
}
