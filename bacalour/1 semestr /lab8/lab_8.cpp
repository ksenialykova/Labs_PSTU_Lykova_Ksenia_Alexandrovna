#define _CRT_SECURE_NO_WARNINGS // Отключает предупреждения Visual Studio об устаревших функциях fopen/fread/fwrite
#include <iostream>
#include <cstdio>   // Для работы с бинарными файлами (FILE, fopen, fread, fwrite, fclose, remove, rename)
#include <clocale>  

using namespace std;


// СТРУКТУРА «ВИДЕОКАССЕТА»
struct videotape
{
    char name[50];      // название фильма
    char director[50];  // режиссёр
    int time;           // продолжительность (в минутах)
    float price;        // цена (в рублях)
};

// ФУНКЦИЯ ВВОДА ОДНОЙ КАССЕТЫ
// Считывает данные с клавиатуры и возвращает заполненную структуру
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
    return vc; // Возвращаем готовую запись
}

// ФУНКЦИЯ ПЕЧАТИ (ПРОСМОТРА) ФАЙЛА
// Открывает бинарный файл для чтения и выводит все записи на экран
void show(const char* name)
{
    FILE* f = fopen(name, "rb"); // "rb" — чтение бинарного файла
    if (!f) // Проверка на ошибку открытия
    {
        cout << "Ошибка открытия файла!\n";
        return;
    }
    videotape vc;
    int i = 0; // Счётчик записей
    cout << "\nСодержимое файла: \n";
    // Читаем по одной структуре, пока fread возвращает 1 (успешно прочитан 1 элемент)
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
    fclose(f); // Закрываем файл
}

// ФУНКЦИЯ УДАЛЕНИЯ ЭЛЕМЕНТОВ ПО ЦЕНЕ
// Удаляет все кассеты, цена которых выше заданной (maxprice)
void deletebyprice(const char* name)
{
    float maxprice;
    cout << "Введите максимальную цену: ";
    cin >> maxprice;

    FILE* in = fopen(name, "rb");       // Исходный файл (чтение)
    FILE* out = fopen("temp.dat", "wb"); // Временный файл (запись)
    if (!in || !out) // Проверка на ошибку открытия обоих файлов
    {
        cout << "Ошибка открытия!\n";
        return;
    }

    videotape vc;
    int deleted = 0; // Счётчик удалённых записей
    // Построчно (поструктурно) читаем исходный файл
    while (fread(&vc, sizeof(videotape), 1, in) == 1)
    {
        // Если цена НЕ выше заданной — оставляем запись
        if (vc.price <= maxprice)
            fwrite(&vc, sizeof(videotape), 1, out);
        else
            deleted++; // Иначе считаем удалённой
    }

    fclose(in);
    fclose(out);
    remove(name);               // Удаляем старый файл
    rename("temp.dat", name);   // Переименовываем временный файл в исходное имя
    cout << "Удалено: " << deleted << endl;
}

// ФУНКЦИЯ ДОБАВЛЕНИЯ 3 ЭЛЕМЕНТОВ В КОНЕЦ ФАЙЛА
// Открывает файл в режиме дозаписи ("ab") и добавляет 3 кассеты
void Add(const char* name)
{
    FILE* f = fopen(name, "ab"); // "ab" — добавление в конец бинарного файла
    if (!f)
    {
        cout << "Ошибка открытия!\n";
        return;
    }
    for (int i = 0; i < 3; i++)
    {
        cout << "\nНовая кассета #" << i + 1 << ":\n";
        videotape vc = input(); // Ввод новой кассеты
        fwrite(&vc, sizeof(videotape), 1, f); // Запись в конец файла
    }
    fclose(f);
}

int main()
{
    setlocale(LC_ALL, ".65001");

    const char* file = "cassettes.dat"; // Имя бинарного файла

    // Создаём файл и вводим 3 кассеты через функцию input
    FILE* f = fopen(file, "wb"); // "wb" — создание/перезапись бинарного файла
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

    // 2. Удалить по цене (все элементы с ценой выше заданной)
    deletebyprice(file);
    show(file);

    // 3. Добавить 3 элемента в конец файла
    Add(file);
    show(file);

    return 0;
}
