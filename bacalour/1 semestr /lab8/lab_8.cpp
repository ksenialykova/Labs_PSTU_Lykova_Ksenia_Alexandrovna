#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <clocale>
using namespace std;

struct videotape
{
    char name[50];
    char director[50];
    int time;
    float price;
};

// Функция ввода одной кассеты
videotape input()
{
    videotape vc;
    cout << "Название фильма: ";
    cin >> vc.name;
    cout << "Режиссёр: ";
    cin >> vc.director;
    cout << "Продолжительность(мин): ";
    cin >> vc.time;
    cout << "Цена: ";
    cin >> vc.price;
    return vc;
}

// Функция печати файла 
void show(const char* name)
{
    FILE* f = fopen(name, "rb");
    if (!f)
    {
        cout << "Ошибка открытия файла!\n";
        return;
    }
    videotape vc;
    int i = 0;
    cout << "\nСодержимое файла: \n";
    while (fread(&vc, sizeof(videotape), 1, f) == 1)
    {
        i++;
        cout << i << ") " << vc.name
             << " | " << vc.director
             << " | " << vc.time << " мин."
             << " | " << vc.price << " руб." << endl;
    }
    if (i == 0)
    {
        cout << "\nФайл пуст!\n";
    }
    fclose(f);
}

// Функция удаления по цене
void deletebyprice(const char* name)
{
    float maxprice;
    cout << "Введите максимальную цену: ";
    cin >> maxprice;

    FILE* in = fopen(name, "rb");
    FILE* out = fopen("temp.dat", "wb");
    if (!in || !out)
    {
        cout << "Ошибка открытия!\n";
        return;
    }

    videotape vc;
    int deleted = 0;
    while (fread(&vc, sizeof(videotape), 1, in) == 1)
    {
        if (vc.price <= maxprice)
            fwrite(&vc, sizeof(videotape), 1, out);
        else
            deleted++;
    }

    fclose(in);
    fclose(out);
    remove(name);
    rename("temp.dat", name);
    cout << "Удалено: " << deleted << endl;
}

// Функция добавления 3 элементов
void Add(const char* name)
{
    FILE* f = fopen(name, "ab");
    if (!f)
    {
        cout << "Ошибка открытия!\n";
        return;
    }
    for (int i = 0; i < 3; i++)
    {
        cout << "\nНовая кассета #" << i + 1 << ":\n";
        videotape vc = input();
        fwrite(&vc, sizeof(videotape), 1, f);
    }
    fclose(f);
}

int main()
{
    setlocale(LC_ALL, "");

    const char* file = "cassettes.dat";

    // Создаём файл и вводим 3 кассеты через функцию input
    FILE* f = fopen(file, "wb");
    if (!f)
    {
        cout << "Ошибка создания файла!\n";
        return 1;
    }

    cout << "Введите 3 кассеты:\n";
    for (int i = 0; i < 3; i++)
    {
        cout << "\nКассета #" << i + 1 << ":\n";
        videotape vc = input();
        fwrite(&vc, sizeof(videotape), 1, f);
    }
    fclose(f);

    // 1. Показать исходный файл
    show(file);

    // 2. Удалить по цене
    deletebyprice(file);
    show(file);

    // 3. Добавить 3 элемента
    Add(file);
    show(file);

    return 0;
}