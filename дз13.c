#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Функция варианта 4: количество букв между первым и последним словом
int count_letters_between(const char* str) {
    int len = (int)strlen(str);
    int i = 0;

    // 1. Пропускаем пробелы в начале строки до первого слова
    while (i < len && isspace((unsigned char)str[i])) {
        i++;
    }
    if (i == len) return 0; // строка пустая или из одних пробелов

    // 2. Находим конец первого слова
    int end_first = i;
    while (end_first < len && !isspace((unsigned char)str[end_first])) {
        end_first++;
    }

    // 3. Ищем начало последнего слова с конца строки
    int end_last = len - 1;
    while (end_last >= 0 && isspace((unsigned char)str[end_last])) {
        end_last--; // пропускаем '\n', '\r', пробелы в конце
    }
    if (end_last < 0) return 0;

    int start_last = end_last;
    while (start_last > 0 && !isspace((unsigned char)str[start_last - 1])) {
        start_last--;
    }

    // 4. Если в строке только одно слово или между ними нет слов
    if (start_last <= end_first) {
        return 0;
    }

    // 5. Считаем количество букв на отрезке (end_first; start_last)
    int count = 0;
    for (int k = end_first; k < start_last; k++) {
        if (isalpha((unsigned char)str[k])) {
            count++;
        }
    }

    return count;
}

int main(void) {
    char str[256];

    puts("Введите предложение:");
    if (fgets(str, sizeof(str), stdin) == NULL) {
        puts("Ошибка ввода!");
        return 1;
    }

    int result = count_letters_between(str);
    printf("Количество букв после первого и до последнего слова: %d\n", result);

    return 0;
}