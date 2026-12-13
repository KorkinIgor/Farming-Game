#define _CRT_SECURE_NO_WARNINGS
#include "utils.h"
#include <stdio.h>
#include <string.h> 

void cell_cleaning(void) {
    int c;
    printf("Некорректный ввод. Нажмите Enter для продолжения...\n");
    while ((c = getchar()) != '\n' && c != EOF);
}

void parser(void) {
    FILE* file = fopen("input.txt", "r");
    if (!file) {
        printf("Не удалось открыть файл input.txt\n");
        return;
    }

    char line[256];
    int parsed_count = 0, skipped_count = 0;

    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '\n' || line[0] == '#') {
            skipped_count++;
            continue;
        }

        char* separator = strchr(line, '=');
        if (!separator) {
            skipped_count++;
            continue;
        }

        *separator = '\0'; // Разделяем строку
        char* key = line;
        char* value = separator + 1;

        // Убираем \n в конце value
        size_t len = strlen(value);
        if (len > 0 && value[len - 1] == '\n') value[len - 1] = '\0';

        if (strlen(key) == 0 || strlen(value) == 0) {
            skipped_count++;
            continue;
        }

        printf("%s=%s\n", key, value);

        FILE* out_file = fopen("output.txt", "a");
        if (out_file) {
            fprintf(out_file, "%s=%s\n", key, value);
            fclose(out_file);
        }
        parsed_count++;
    }
    fclose(file);
    printf("Обработано строк: %d | Пропущено: %d\n", parsed_count, skipped_count);
}