#include <iostream>
#include <cmath>
#include <iomanip>
#include <cstdarg>
#include <limits>

using namespace std;

// =========================================================
// Пункт 1. Структурированный тип и функция с умалчиваемыми параметрами
// =========================================================
struct CircleParams {
    double radius;      // радиус
    double angle;       // угол в градусах
    double k;           // коэффициент
};

// Параметры по умолчанию можно опускать только с конца!
double calcSector(const CircleParams& p, double scale = 1.0, double add = 0.0) {
    return (M_PI * p.radius * p.radius * (p.angle / 360.0) * scale) + add;
}

// =========================================================
// Пункт 2. Функция с переменным числом параметров (через количество)
// =========================================================
double sumVarCount(int count, ...) {
    va_list args;
    va_start(args, count);
    double sum = 0.0;
    for (int i = 0; i < count; ++i) {
        sum += va_arg(args, double);
    }
    va_end(args);
    return sum;
}

// Функция с переменным числом параметров (через признак конца списка = -1)
double sumVarSentinel(double first, ...) {
    va_list args;
    va_start(args, first);
    double sum = first;
    double val = va_arg(args, double);
    while (fabs(val + 1.0) > 1e-9) { // -1 как признак конца
        sum += val;
        val = va_arg(args, double);
    }
    va_end(args);
    return sum;
}

// =========================================================
// Пункт 3. Перегруженные функции для массивов char, int, double
// =========================================================
void processArray(char arr[], int n) {
    cout << "char array: ";
    for (int i = 0; i < n; ++i) cout << arr[i] << " ";
    cout << endl;
}

void processArray(int arr[], int n) {
    int sum = 0;
    for (int i = 0; i < n; ++i) sum += arr[i];
    cout << "int array sum = " << sum << endl;
}

void processArray(double arr[], int n) {
    double sum = 0.0;
    for (int i = 0; i < n; ++i) sum += arr[i];
    cout << "double array sum = " << fixed << setprecision(3) << sum << endl;
}

// =========================================================
// Пункт 4. Шаблон функции вместо перегруженных функций
// =========================================================
template <typename T>
void processArrayTemplate(T arr[], int n) {
    T sum = 0;
    for (int i = 0; i < n; ++i) sum += arr[i];
    cout << "Template sum = " << sum << endl;
}

// =========================================================
// Пункт 5. Численные методы (уравнение передаётся через указатель)
// =========================================================
// Уравнение 11 варианта: F(x) = x - 2 + sin(1/x) = 0
double equation(double x) {
    return x - 2.0 + sin(1.0 / x);
}

// Производная для метода Ньютона
double derivative(double x) {
    return 1.0 - cos(1.0 / x) / (x * x);
}

// Итерационная функция f(x) = x - lambda * F(x)
double iterFunc(double x) {
    double lambda = -0.5; // подбирается для сходимости |f'(x)| < 1
    return x + lambda * equation(x);
}

// Метод половинного деления
double bisectionMethod(double (*f)(double), double a, double b, double eps) {
    double c;
    while (fabs(b - a) > eps) {
        c = (a + b) / 2.0;
        if (f(a) * f(c) < 0)
            b = c;
        else
            a = c;
    }
    return (a + b) / 2.0;
}

// Метод Ньютона
double newtonMethod(double (*f)(double), double (*df)(double), double a, double b, double eps) {
    double x0;
    if (f(a) * df(a) > 0) x0 = a;
    else x0 = b;

    double x1 = x0 - f(x0) / df(x0);
    while (fabs(x1 - x0) > eps) {
        x0 = x1;
        x1 = x0 - f(x0) / df(x0);
    }
    return x1;
}

// Метод итераций
double iterationMethod(double (*f)(double), double x0, double eps) {
    double x1 = f(x0);
    while (fabs(x1 - x0) > eps) {
        x0 = x1;
        x1 = f(x0);
    }
    return x1;
}

// =========================================================
// Главная функция
// =========================================================
int main() {
    setlocale(LC_ALL, "Russian");

    cout << "=== Пункт 1: Умалчиваемые параметры (struct) ===" << endl;
    CircleParams cp{2.0, 90.0, 1.0};
    cout << "1) Все параметры явно:     " << calcSector(cp, 1.0, 0.0) << endl;
    cout << "2) Все параметры опущены:  " << calcSector(cp) << endl;
    cout << "3) Часть задана, часть опущена: " << calcSector(cp, 2.0) << endl;

    cout << "\n=== Пункт 2: Переменное число параметров ===" << endl;
    cout << "Сумма 3 чисел (count): " << sumVarCount(3, 1.5, 2.5, 3.0) << endl;
    cout << "Сумма 5 чисел (count): " << sumVarCount(5, 1.0, 2.0, 3.0, 4.0, 5.0) << endl;
    cout << "Сумма с признаком конца (-1): " << sumVarSentinel(2.0, 3.0, 4.0, -1.0) << endl;

    cout << "\n=== Пункт 3: Перегруженные функции ===" << endl;
    char cArr[] = {'A', 'B', 'C'};
    int iArr[] = {1, 2, 3, 4};
    double dArr[] = {1.1, 2.2, 3.3};
    processArray(cArr, 3);
    processArray(iArr, 4);
    processArray(dArr, 3);

    cout << "\n=== Пункт 4: Шаблон функции ===" << endl;
    processArrayTemplate(cArr, 3);
    processArrayTemplate(iArr, 4);
    processArrayTemplate(dArr, 3);

    cout << "\n=== Пункт 5: Решение уравнения (точность >= 0.001) ===" << endl;
    double eps = 1e-4; // точность выше требуемой 0.001
    double exactRoot = 1.967; // точное/эталонное значение из задания

    double rootBisect = bisectionMethod(equation, 1.0, 2.0, eps);
    double rootNewton = newtonMethod(equation, derivative, 1.0, 2.0, eps);
    double rootIter   = iterationMethod(iterFunc, 1.5, eps);

    cout << fixed << setprecision(6);
    cout << "Метод половинного деления: x = " << rootBisect
         << " | погрешность = " << fabs(rootBisect - exactRoot) << endl;
    cout << "Метод Ньютона:             x = " << rootNewton
         << " | погрешность = " << fabs(rootNewton - exactRoot) << endl;
    cout << "Метод итераций:            x = " << rootIter
         << " | погрешность = " << fabs(rootIter - exactRoot) << endl;

    return 0;
}