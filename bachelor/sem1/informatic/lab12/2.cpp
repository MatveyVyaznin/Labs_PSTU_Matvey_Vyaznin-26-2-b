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

// Первая производная F'(x) = 1.5 * cos(sqrt(x)) / sqrt(x) + 0.35
double dF(double x) {
    return (1.5 * cos(sqrt(x))) / sqrt(x) + 0.35;
}

// Вторая производная F''(x) для проверки условия сходимости Фурье
double d2F(double x) {
    double s = sqrt(x);
    return -0.75 * (cos(s) / (x * s) + sin(s) / x);
}

// Функция решения уравнения методом Ньютона (методом касательных)
// Уравнение и его производная передаются через указатели на функции
double solveNewton(double (*f)(double), double (*df)(double), double x0, double eps) {
    int step = 0;
    double x_prev = x0;
    double x_next = x0;

    cout << fixed << setprecision(6);

    while (true) {
        step++;
        double df_val = df(x_prev);
        if (fabs(df_val) < 1e-12) {
            cout << "Ошибка: производная близка к нулю, деление невозможно." << endl;
            return x_prev;
        }

        x_next = x_prev - f(x_prev) / df_val;
        double diff = fabs(x_next - x_prev);

        cout << "Шаг " << setw(2) << step << ": "
             << "x_prev = " << x_prev << ", "
             << "x_next = " << x_next << ", "
             << "|x_next - x_prev| = " << diff << ", "
             << "F(x_next) = " << showpos << f(x_next) << noshowpos << endl;

        if (diff < eps) {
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
    double eps = 0.000001;

    // Выбор начального приближения x0 по условию F(x0) * F''(x0) > 0
    double x0 = (F(a) * d2F(a) > 0.0) ? a : b;

    cout << "Решение уравнения 3*sin(sqrt(x)) + 0.35*x - 3.8 = 0" << endl;
    cout << "Метод: Ньютона (касательных), отрезок [" << a << "; " << b << "], точность eps = " << eps << endl;
    cout << fixed << setprecision(6);
    cout << "Начальное приближение: x0 = " << x0 << " (F(x0)*F''(x0) = " << F(x0) * d2F(x0) << " > 0)" << endl << endl;

    // Передаём функции F и dF по указателю
    double root = solveNewton(F, dF, x0, eps);

    cout << "\nПриближённый корень (6 знаков): " << fixed << setprecision(6) << root << endl;
    cout << "Округлённый корень (4 знака):   " << fixed << setprecision(4) << root << endl;
    cout << "Точное значение по варианту:   2.2985" << endl;

    system("pause");
    return 0;
}
