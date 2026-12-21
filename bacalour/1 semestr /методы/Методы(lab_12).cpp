#include <iostream>   // cout
#include <cmath>      // sqrt, log, fabs
#include <cstdarg>    // переменное число параметров

using namespace std;

// Пункт 1. Расстояние между двумя точками
// Структурированный тип: точка на плоскости
struct Point {
    double x;
    double y;
};

// Параметры по умолчанию: если точку не передали, берётся значение после "="
// Опускать параметры можно только с конца
void printDistance(Point p1 = {0, 0}, Point p2 = {1, 1}) {
    double dx = p2.x - p1.x;              // разность по оси X
    double dy = p2.y - p1.y;              // разность по оси Y
    double d = sqrt(dx * dx + dy * dy);   // теорема Пифагора
    cout << "От (" << p1.x << "; " << p1.y << ") до (" << p2.x << "; " << p2.y
         << ") расстояние = " << d << endl;
}

// Пункт 2. Минимальный элемент в списке параметров
// count — сколько чисел передано после него (не меньше 1)
double minElement(int count, ...) {
    va_list args;                       // список дополнительных параметров
    va_start(args, count);              // начинаем чтение после count
    double mn = va_arg(args, double);   // первое число считаем минимальным
    for (int i = 1; i < count; ++i) {
        double value = va_arg(args, double);
        if (value < mn) mn = value;     // нашли меньше — запоминаем
    }
    va_end(args);                       // заканчиваем работу со списком
    return mn;
}

// Общая печать массива
// T — любой тип: печатаем элементы через пробел
template <typename T>
void printArray(const T* arr, int n) {
    for (int i = 0; i < n; ++i) cout << arr[i] << " ";
    cout << endl;
}

// Пункт 3. Удаление элемента с заданным ключом (перегрузка)
// Ключ — значение элемента. Удаляется первое совпадение.
// arr и n передаются по ссылке (&), потому что функция их меняет
void removeKey(char*& arr, int& n, char key) {
    int pos = 0;
    while (pos < n && arr[pos] != key) ++pos;   // ищем ключ
    if (pos == n) return;                       // не нашли — ничего не делаем
    char* res = new char[n - 1];                // новый массив на 1 меньше
    for (int i = 0, j = 0; i < n; ++i)
        if (i != pos) res[j++] = arr[i];        // копируем всё, кроме pos
    delete[] arr;                               // освобождаем старую память
    arr = res;
    --n;
}

void removeKey(int*& arr, int& n, int key) {
    int pos = 0;
    while (pos < n && arr[pos] != key) ++pos;   // ищем позицию ключа
    if (pos == n) return;                       // ключа нет
    int* res = new int[n - 1];          // новый массив на 1 меньше
    for (int i = 0, j = 0; i < n; ++i)
        if (i != pos) res[j++] = arr[i];        // копируем остальные
    delete[] arr;                               // удаляем старый массив
    arr = res;                                  // указатель на новый
    --n;                                        // длина стала меньше
}

// Для double == подходит, так как ключ — точно то же записанное значение
void removeKey(double*& arr, int& n, double key) {
    int pos = 0;
    while (pos < n && arr[pos] != key) ++pos;   // ищем позицию ключа
    if (pos == n) return;                       // ключа нет
    double* res = new double[n - 1];          // новый массив на 1 меньше
    for (int i = 0, j = 0; i < n; ++i)
        if (i != pos) res[j++] = arr[i];        // копируем остальные
    delete[] arr;                               // удаляем старый массив
    arr = res;                                  // указатель на новый
    --n;                                        // длина стала меньше
}

// Пункт 4. Один шаблон вместо трёх функций
// T заменяется компилятором на char, int или double
template <typename T>
void removeKeyT(T*& arr, int& n, T key) {
    int pos = 0;
    while (pos < n && arr[pos] != key) ++pos;   // ищем позицию ключа
    if (pos == n) return;                       // ключа нет
    T* res = new T[n - 1];          // новый массив на 1 меньше
    for (int i = 0, j = 0; i < n; ++i)
        if (i != pos) res[j++] = arr[i];        // копируем остальные
    delete[] arr;                               // удаляем старый массив
    arr = res;                                  // указатель на новый
    --n;                                        // длина стала меньше
}

// Пункт 5. Метод Ньютона: 0.1x^2 - x ln x = 0 на [1; 2]
double F(double x)  { return 0.1 * x * x - x * log(x); }   // log — это ln
double F1(double x) { return 0.2 * x - log(x) - 1; }       // первая производная
double F2(double x) { return 0.2 - 1 / x; }                // вторая производная

// Уравнение и производные передаются через указатели на функции
double newton(double (*f)(double), double (*f1)(double), double (*f2)(double),
              double a, double b, double eps) {
    // Начальная точка: тот конец, где F(x) * F''(x) > 0
    double x = (f(a) * f2(a) > 0) ? a : b;
    cout << "F(a)*F''(a) = " << f(a) * f2(a) << ", F(b)*F''(b) = " << f(b) * f2(b) << endl;
    cout << "Начальная точка x0 = " << x << endl;

    int step = 0;
    double diff;
    do {
        double next = x - f(x) / f1(x);   // формула Ньютона
        diff = fabs(next - x);            // насколько изменилось приближение
        cout << "\nШаг " << ++step << ":" << endl;
        cout << "  x = " << x << ", F(x) = " << f(x) << ", F'(x) = " << f1(x) << endl;
        cout << "  новое x = x - F(x)/F'(x) = " << next << endl;
        cout << "  |разность| = " << diff
             << (diff > eps ? " > eps, продолжаем" : " <= eps, стоп") << endl;
        x = next;
    } while (diff > eps);
    return x;
}

// Метод половинного деления
// Идея: если на концах отрезка F имеет разные знаки, корень внутри.
// Делим отрезок пополам и оставляем ту половину, где знаки разные.
double bisection(double (*f)(double),   // указатель на уравнение
                 double a, double b,    // границы отрезка
                 double eps) {          // точность
    int step = 0;                       // счётчик шагов
    while (b - a > eps) {               // пока отрезок длиннее точности
        double c = (a + b) / 2;         // середина отрезка
        cout << "\nШаг " << ++step << ": [" << a << "; " << b << "], середина c = " << c << endl;
        cout << "  F(a) = " << f(a) << ", F(c) = " << f(c) << endl;
        if (f(a) * f(c) < 0) {          // знаки разные: корень слева
            b = c;                      // двигаем правую границу
            cout << "  знаки разные, берём левую половину" << endl;
        } else {                        // иначе корень справа
            a = c;                      // двигаем левую границу
            cout << "  знаки одинаковые, берём правую половину" << endl;
        }
        cout << "  длина отрезка = " << b - a << endl;
    }
    return (a + b) / 2;                 // ответ: середина последнего отрезка
}

// Метод итераций 
// Уравнение F(x) = 0 заменяем на x = x + lambda * F(x).
// При lambda = 1 на [1; 2] модуль производной правой части меньше 1,
// поэтому приближения сходятся к корню.
double iteration(double (*f)(double),   // указатель на уравнение
                 double x,              // начальное приближение
                 double eps) {          // точность
    const double lambda = 1.0;
    int step = 0;
    double diff;                        // изменение x за один шаг
    do {
        double next = x + lambda * f(x);   // новое приближение
        diff = fabs(next - x);             // модуль разности
        cout << "\nШаг " << ++step << ": x = " << x << ", F(x) = " << f(x) << endl;
        cout << "  новое x = x + F(x) = " << next << endl;
        cout << "  |разность| = " << diff
             << (diff > eps ? " > eps, продолжаем" : " <= eps, стоп") << endl;
        x = next;                          // переходим к следующему шагу
    } while (diff > eps);
    return x;
}

//  Таблицы: те же расчёты, но каждый шаг — одна строка 
// \t — табуляция, с её помощью числа стоят ровными столбцами
void bisectionTable(double (*f)(double), double a, double b, double eps) {
    cout << "\nТаблица: половинное деление (c — середина отрезка)" << endl;
    cout << "N\ta\t\tb\t\tc\t\tF(c)\t\tb-a\t\t" << endl;
    for (int n = 1; b - a > eps; ++n) {
        double c = (a + b) / 2;
        cout << n << "\t" << a << "\t" << b << "\t"
             << c << "\t" << f(c) << "\t" << b - a << "\t" << endl;
        if (f(a) * f(c) < 0) b = c;   // корень слева
        else a = c;                   // корень справа
    }
}

void newtonTable(double (*f)(double), double (*f1)(double), double x, double eps) {
    cout << "\nТаблица: метод Ньютона" << endl;
    cout << "N\tx\t\tF(x)\t\tF'(x)\t\tnew x\t\t|dx|\t\t" << endl;
    double diff;
    int n = 0;
    do {
        double next = x - f(x) / f1(x);   // формула Ньютона
        diff = fabs(next - x);
        cout << ++n << "\t" << x << "\t" << f(x) << "\t"
             << f1(x) << "\t" << next << "\t" << diff << "\t" << endl;
        x = next;
    } while (diff > eps);
}

void iterationTable(double (*f)(double), double x, double eps) {
    cout << "\nТаблица: метод итераций" << endl;
    cout << "N\tx\t\tF(x)\t\tnew x\t\t|dx|\t\t" << endl;
    double diff;
    int n = 0;
    do {
        double next = x + f(x);           // lambda = 1
        diff = fabs(next - x);
        cout << ++n << "\t" << x << "\t" << f(x) << "\t"
             << next << "\t" << diff << "\t" << endl;
        x = next;
    } while (diff > eps);
}

int main() {
    cout << "=== Пункт 1 ===" << endl;
    printDistance({1, 2}, {4, 6});   // все параметры заданы явно
    printDistance();                 // все опущены
    printDistance({3, 4});           // первый задан, второй опущен

    cout << "\n=== Пункт 2 ===" << endl;
    // числа пишем с точкой, чтобы они были типа double
    cout << "Минимум из 3: " << minElement(3, 5.0, 2.0, 8.0) << endl;
    cout << "Минимум из 5: " << minElement(5, 7.0, 3.0, -1.0, 4.0, 9.0) << endl;

    cout << "\n=== Пункт 3: перегруженные функции ===" << endl;
    int n1 = 3, n2 = 4, n3 = 3;
    // new выделяет память под динамические массивы
    char* c = new char[n1]{'A', 'B', 'C'};
    int* i = new int[n2]{1, 2, 3, 4};
    double* d = new double[n3]{1.1, 2.2, 3.3};
    // удаляем по ключу и сразу печатаем результат
    removeKey(c, n1, 'B');  printArray(c, n1);
    removeKey(i, n2, 3);    printArray(i, n2);
    removeKey(d, n3, 1.1);  printArray(d, n3);

    cout << "\n=== Пункт 4: шаблон ===" << endl;
    // компилятор сам определяет T по типу массива
    removeKeyT(c, n1, 'A');  printArray(c, n1);
    removeKeyT(i, n2, 1);    printArray(i, n2);
    removeKeyT(d, n3, 3.3);  printArray(d, n3);
    // освобождаем память
    delete[] c;
    delete[] i;
    delete[] d;

    cout << "\n=== Пункт 5: три метода ===" << endl;
    cout << fixed;
    cout.precision(6);   // 6 знаков после точки
    double eps = 0.0001;                // точность (требуется не хуже 0.001)
    double exact = 1.1183;              // точное значение из задания

    cout << "\n--- Половинное деление ---" << endl;
    double r1 = bisection(F, 1, 2, eps);        // F передаётся как указатель

    cout << "\n--- Метод Ньютона ---" << endl;
    double r2 = newton(F, F1, F2, 1, 2, eps);

    cout << "\n--- Метод итераций ---" << endl;
    double r3 = iteration(F, 1.5, eps);         // начинаем с середины отрезка

    cout << "\n=== Таблицы ===" << endl;
    bisectionTable(F, 1, 2, eps);
    newtonTable(F, F1, 2, eps);       // x0 = 2, как в пошаговом решении
    iterationTable(F, 1.5, eps);

    cout << "\n=== Сравнение с точным значением " << exact << " ===" << endl;
    cout << "Половинное деление: " << r1 << ", погрешность " << fabs(r1 - exact) << endl;
    cout << "Ньютон:             " << r2 << ", погрешность " << fabs(r2 - exact) << endl;
    cout << "Итерации:           " << r3 << ", погрешность " << fabs(r3 - exact) << endl;
    return 0;
}
