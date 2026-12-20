#include <iostream>
#include <cstring>  
#include <cctype>   

using namespace std;

int main()
{
    setlocale(LC_ALL, "65.001");

    // Исходная строка (максимум 255 символов + нулевой символ = 256)
    char str[256];
    cout << "Введите строку: ";
    // Замена функции Gets(s). Читает строку с пробелами до '\n'
    // Второй аргумент — максимальный размер буфера (256).
    cin.getline(str, 256);

    // Три буфера для накопления слов по категориям.
    // Инициализированы пустой строкой (первый байт '\0').
    char digitsStr[256] = "";  // Слова только из цифр
    char lettersStr[256] = ""; // Слова только из букв
    char mixedStr[256] = "";   // Смешанные слова (буквы + цифры)

    int len = strlen(str); // Текущая длина исходной строки
    int i = 0;             // Индекс для прохода по строке

    // Внешний цикл: проходим по всей строке
    while (i < len)
    {
        // 1. Пропускаем разделители (пробелы и точку)
        // Так обрабатываются несколько пробелов подряд и точка в конце
        while (i < len && (str[i] == ' ' || str[i] == '.'))
        {
            i++;
        }

        // Если после пропуска разделителей достигли конца строки — выход
        if (i >= len) break;

        // 2. Выделяем очередное слово в отдельный буфер word
        char word[256];
        int w_len = 0;

        // Копируем символы, пока не встретим пробел, точку или конец строки
        while (i < len && str[i] != ' ' && str[i] != '.')
        {
            word[w_len] = str[i];
            w_len++;
            i++;
        }
        // Завершаем C-строку нулевым символом 
        word[w_len] = '\0';

        // 3. Анализируем состав слова:
        //    hasDigit  — есть хотя бы одна цифра
        //    hasLetter — есть хотя бы одна буква
        //    hasOther  — есть прочие символы (знаки препинания, спецсимволы и т.п.)
        bool hasDigit = false;
        bool hasLetter = false;
        bool hasOther = false;

        for (int j = 0; j < w_len; j++)
        {
            if (isdigit(word[j]))       hasDigit = true;
            else if (isalpha(word[j])) hasLetter = true;
            else                       hasOther = true;
        }

        // 4. Распределяем слово в соответствующий буфер:
        //    - Только цифры: есть цифры, нет букв и нет прочих
        if (hasDigit && !hasLetter && !hasOther)
        {
            strcat(digitsStr, word); // Добавляем слово
            strcat(digitsStr, " ");  // Добавляем разделитель-пробел
        }
        //    - Только буквы: есть буквы, нет цифр и нет прочих
        else if (hasLetter && !hasDigit && !hasOther)
        {
            strcat(lettersStr, word);
            strcat(lettersStr, " ");
        }
        //    - Все остальное: смешанные слова (буквы+цифры) или спецсимволы
        else
        {
            strcat(mixedStr, word);
            strcat(mixedStr, " ");
        }
    }

    // 5. Вывод результата: сначала цифровые, затем буквенные, затем смешанные
    cout << "Результат: ";
    cout << digitsStr << lettersStr << mixedStr << endl;

    return 0;
}
