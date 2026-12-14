#include <iostream>
#include <cmath>
#include <iomanip>
#include <random>
#define r long double
using namespace std;
r h = 3 * pow(10,-4932);
r eps = 3 * pow(10,-3000);

r func(r x){
    return x - 2 + sin(1/x);
}
r func1(r x){
    return 1+cos(x);
}
r func2(r x){
    return -sin(x);
}
r func3(r x){
    return 2 - sin(1/x);
}
r func4(r x){
    return cos(1/x) / x / x;
}

r p(r x){
    r f = (func(x + h) - func(x)) / h;
    return f;
}

int main(){
    //метод половинного деления
    {
        r a = 1, b = 2;
        r c = (a+b)/2;

        while(abs(a-b) > eps){
            if(func(a) * func(c) < 0){
                b = c;
                c = (a+b)/2;
            }
            else{
                a = c;
                c = (a+b)/2;
            }
        }
    cout << fixed << setprecision(40) << a << endl;
    }

    //метод Ньютона
    {
        r a = 1, b = 2, x0, x1;
        if(func(a) * func2(a) > 0) x0 = a;
        else if(func(b) * func2(b) > 0) x0 = b;
        else{
            cout << "метод ньютона не подходит для этой формулы";
            goto skip;
        }
        x1 = x0 - func(x0)/func1(x0);
        while(abs(x0-x1) > eps){
            x0 = x1;
            x1 = x1 = x0 - func(x0)/func1(x0);
        }
    cout << fixed << setprecision(40) << x1 << endl;
    }
skip:
    //метод итераций
    {
        r x0, x1; int k = 0;
        random_device rd; mt19937 gen(rd()); //вихрь Мерсенна
        uniform_real_distribution<long double> dis(1.0, 2.0);
        do{x0 = dis(gen); ++k;} while( abs(func4(x0) < 1 && k < 10000 ) < 1 );
        x1 = func3(x0);
        while(abs(x1-x0) > eps){
            x0 = x1;
            x1 = func3(x0);
        }
    cout << fixed << setprecision(40) << x1 << endl;
    }
    return 0;
}
