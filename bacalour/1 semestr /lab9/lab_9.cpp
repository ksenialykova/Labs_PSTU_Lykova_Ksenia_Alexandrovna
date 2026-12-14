#include <iostream>
#include <cstdio>
#include <cstring>
#include <clocale>
using namespace std;

const int MAXLINE = 256;

// Создание файла F1 (не менее 10 строк)
void inlinedata() {
    FILE* f = fopen("f1.txt", "w");
    if (!f) { cout << "Не удалось создать f1.txt\n"; return; }

    int n;
    do {
        cout << "Введите колличество строк (не менее 10): ";
        cin >> n;
    } while (n < 10);
    cin.ignore();                        // съели '\n' после числа

    char str[MAXLINE];
    cout << "Вводите строки:\n";
    for (int i = 0; i < n; ++i) {
        cin.getline(str, sizeof(str));
        fputs(str, f);
        fputc('\n', f);
    }
    fclose(f);
}

// Поиск номера строки, содержащей самое короткое слово
int findShortestLine() {
    FILE* f = fopen("f1.txt", "r");
    if (!f) return 0;

    const char* delims = " \t\n\r,.;:!?-";
    char buf[MAXLINE], tmp[MAXLINE];
    int lineNo = 0, bestLine = 0;
    size_t bestLen = 0;

    while (fgets(buf, sizeof(buf), f)) {
        ++lineNo;
        strcpy(tmp, buf);                // strtok портит строку, работаем с копией
        for (char* p = strtok(tmp, delims); p; p = strtok(NULL, delims)) {
            size_t len = strlen(p);
            if (bestLine == 0 || len < bestLen) {   // строго меньше: берём первое вхождение
                bestLen = len;
                bestLine = lineNo;
            }
        }
    }
    fclose(f);
    return bestLine;
}

// Копирование F1 -> F2 без строки с номером skip
void copy(int skip) {
    FILE* f1 = fopen("f1.txt", "r");
    FILE* f2 = fopen("f2.txt", "w");
    if (!f1 || !f2) {
        cout << "Ошибка открытия файлов\n";
        if (f1) fclose(f1);
        if (f2) fclose(f2);
        return;
    }

    char m[MAXLINE];
    int lineNo = 0;
    while (fgets(m, sizeof(m), f1) != NULL) {
        ++lineNo;
        if (lineNo != skip)
            fputs(m, f2);
    }
    fclose(f1);
    fclose(f2);
}

// Вывод файла на экран
void read(const char* name) {
    FILE* f = fopen(name, "r");
    if (!f) return;
    char m[MAXLINE];
    while (fgets(m, sizeof(m), f)) fputs(m, stdout);
    fclose(f);
}

int main() {
    setlocale(LC_ALL, ".65001");

    inlinedata();

    int line = findShortestLine();
    copy(line);

    cout << "\nСодержимое f2:\n";
    read("f2.txt");

    if (line)
        cout << "\nНомер строки с самым коротким словом: " << line << endl;
    else
        cout << "\nСлов в файле нет" << endl;

    return 0;
}
