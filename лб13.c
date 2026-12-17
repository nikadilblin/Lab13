#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

// Перевод символа в заглавный (латиница + кириллица)
char to_upper_char(char c) {
    unsigned char uc = (unsigned char)c;
    if (uc >= 'a' && uc <= 'z') return (char)(uc - 32);
    if (uc >= 0xE0 && uc <= 0xFF) return (char)(uc - 32); // CP1251 а-я
    return (char)toupper(uc);
}

// Перевод символа в строчный (латиница + кириллица)
char to_lower_char(char c) {
    unsigned char uc = (unsigned char)c;
    if (uc >= 'A' && uc <= 'Z') return (char)(uc + 32);
    if (uc >= 0xC0 && uc <= 0xDF && uc != 0xD7) return (char)(uc + 32); // CP1251 А-Я
    return (char)tolower(uc);
}

// Вспомогательная функция вывода приветствия с измененным именем
void print_greeting(const char* modified_name) {
    char greeting[128];
    strcpy(greeting, "Привет, ");
    strcat(greeting, modified_name);
    strcat(greeting, "!");
    puts(greeting);
}

int main(void) {
    setlocale(LC_ALL, "");
    char name[50];
    char temp[100];

    // =========================================================
    // ЗАДАНИЕ 1 (Шаги 1-4)
    // =========================================================
    puts("=== Задание 1 ===");
    puts("Пожалуйста, введите ваше имя: ");
    scanf("%49s", name);

    char greeting[100];
    strcpy(greeting, "Привет, ");
    strcat(greeting, name);
    puts(greeting);

    // ---------------------------------------------------------
    // 1.2. Имя заглавными буквами
    // ---------------------------------------------------------
    puts("\n--- 1.2. Имя заглавными буквами ---");
    strcpy(temp, name);
    for (int i = 0; temp[i] != '\0'; i++) {
        temp[i] = to_upper_char(temp[i]);
    }
    print_greeting(temp);

    // ---------------------------------------------------------
    // 1.3. Дополнить восклицательными знаками до 40 символов
    // ---------------------------------------------------------
    puts("\n--- 1.3. Суммарная длина строки 40 символов ---");
    strcpy(greeting, "Привет, ");
    strcat(greeting, name);
    strcat(greeting, "!");
    while (strlen(greeting) < 40) {
        strcat(greeting, "!");
    }
    puts(greeting);
    printf("Текущая длина строки: %zu\n", strlen(greeting));

    // =========================================================
    // ЗАДАНИЕ 2 (все пункты 1-12)
    // =========================================================
    puts("\n================ ЗАДАНИЕ 2 ================");
    size_t len = strlen(name);

    // 1) удваивалась последняя буква введенного имени
    puts("\n1) Удваивается последняя буква:");
    strcpy(temp, name);
    if (len > 0) {
        temp[len] = name[len - 1];
        temp[len + 1] = '\0';
    }
    print_greeting(temp);

    // 2) первая буква имени была строчной, а остальные заглавными (прописными)
    puts("\n2) Первая буква строчная, остальные заглавные:");
    strcpy(temp, name);
    if (len > 0) {
        temp[0] = to_lower_char(temp[0]);
        for (size_t i = 1; i < len; i++) {
            temp[i] = to_upper_char(temp[i]);
        }
    }
    print_greeting(temp);

    // 3) в имени две первые буквы менялись местами (без изменения регистра ввода)
    puts("\n3) Две первые буквы меняются местами:");
    strcpy(temp, name);
    if (len >= 2) {
        char tmp = temp[0];
        temp[0] = temp[1];
        temp[1] = tmp;
    }
    print_greeting(temp);

    // 4) перед последней буквой вставлялся символ подчеркивания
    puts("\n4) Перед последней буквой символ подчеркивания:");
    strcpy(temp, name);
    if (len > 0) {
        temp[len] = temp[len - 1];
        temp[len - 1] = '_';
        temp[len + 1] = '\0';
    }
    print_greeting(temp);

    // 5) имя выводилось наоборот (например, Оля-Яло)
    puts("\n5) Имя наоборот (Имя-Ями):");
    strcpy(temp, name);
    strcat(temp, "-");
    for (int i = (int)len - 1, j = (int)strlen(temp); i >= 0; i--, j++) {
        temp[j] = name[i];
    }
    temp[strlen(name) + 1 + len] = '\0';
    print_greeting(temp);

    // 6) в имени исчезала вторая буква
    puts("\n6) Исчезает вторая буква:");
    strcpy(temp, name);
    if (len >= 2) {
        for (size_t i = 1; i < len; i++) {
            temp[i] = temp[i + 1];
        }
    }
    print_greeting(temp);

    // 7) половина букв имени прописными (заглавными), остальные строчными
    puts("\n7) Половина букв заглавными, остальные строчными:");
    strcpy(temp, name);
    for (size_t i = 0; i < len; i++) {
        if (i < len / 2) {
            temp[i] = to_upper_char(temp[i]);
        }
        else {
            temp[i] = to_lower_char(temp[i]);
        }
    }
    print_greeting(temp);

    // 8) после первых трех букв появлялись три точки, остальная часть не выводится
    puts("\n8) После первых трех букв три точки:");
    strcpy(temp, name);
    if (len > 3) {
        temp[3] = '.';
        temp[4] = '.';
        temp[5] = '.';
        temp[6] = '\0';
    }
    else {
        strcat(temp, "...");
    }
    print_greeting(temp);

    // 9) после каждой буквы имени добавлялся пробел
    puts("\n9) После каждой буквы добавляется пробел:");
    temp[0] = '\0';
    for (size_t i = 0; i < len; i++) {
        size_t pos = strlen(temp);
        temp[pos] = name[i];
        temp[pos + 1] = ' ';
        temp[pos + 2] = '\0';
    }
    print_greeting(temp);

    // 10) вместо буквы 'а' вставлялся символ @
    puts("\n10) Вместо буквы 'а' символ @:");
    strcpy(temp, name);
    for (size_t i = 0; i < len; i++) {
        if (temp[i] == 'a' || temp[i] == 'A') {
            temp[i] = '@';
        }
    }
    print_greeting(temp);

    // 11) каждая предпоследняя буква имени заменялась тире
    puts("\n11) Предпоследняя буква заменяется тире:");
    strcpy(temp, name);
    if (len >= 2) {
        temp[len - 2] = '-';
    }
    print_greeting(temp);

    // 12) в имени утраивалась заглавная буква (первая буква становится заглавной и утраивается)
    puts("\n12) В имени утраивается заглавная буква:");
    strcpy(temp, name);
    if (len > 0) {
        char up = to_upper_char(temp[0]);
        temp[0] = up;
        temp[1] = up;
        temp[2] = up;
        for (size_t i = 1; i < len; i++) {
            temp[i + 2] = name[i];
        }
        temp[len + 2] = '\0';
    }
    print_greeting(temp);

    return 0;
}