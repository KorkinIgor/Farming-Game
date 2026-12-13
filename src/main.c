#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <locale.h>
#include <string.h>
#include <ctype.h>
#include "player.h"
#include "map.h"
#include "utils.h"

void menu_entry(void) {
    printf("\nВыберите команду:\n");
    printf("0 - выйти из игры\n");
    printf("1 - Создать/пересоздать персонажа\n");
    printf("2 - посмотреть время (меню времени)\n");
    printf("3 - карточка игрока\n");
    printf("4 - посмотреть инвентарь\n");
    printf("5 - заменить предмет\n");
    printf("6 - выбросить предмет\n");
    printf("7 - кол-во уникальных предметов\n");
    printf("8 - найти предмет\n");
    printf("9 - записать в дневник\n");
    printf("10 - парсинг файлов\n");
    printf("11 - отправиться в приключение\n");
    printf("[S] - Сохранить персонажа\n");
    printf("[L] - Загрузить персонажа\n");
    printf("[P] - Показать статистику\n");
    printf("> ");
}

int main(void) {
    srand((unsigned int)time(NULL));
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Player* player = NULL;

    bool is_game = true;

    while (is_game) {
        menu_entry();

        char input[10];
        if (scanf("%9s", input) != 1) {
            cell_cleaning();
            continue;
        }

        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        if (strlen(input) == 1 && isalpha(input[0])) {
            char cmd = toupper(input[0]);

            if (cmd == 'S') {
                if (player != NULL) save_game(player);
                else printf("Сначала создайте персонажа!\n");
                continue;
            }
            else if (cmd == 'L') {
                load_game(&player);
                continue;
            }
            else if (cmd == 'P') {
                if (player != NULL) show_stats(player);
                else printf("Сначала создайте персонажа!\n");
                continue;
            }
            else {
                printf("Неизвестная команда!\n");
                continue;
            }
        }

        int choice = atoi(input);

        if (choice == 0) {
            is_game = false;
            if (player != NULL) {
                printf("Автосохранение перед выходом...\n");
                save_game(player);
            }
            continue;
        }

        if (choice == 1) {
            create_or_reset_player(&player);
            continue;
        }

        if (player == NULL) {
            printf("Ошибка: Сначала создайте или загрузите персонажа!\n");
            continue;
        }

        switch (choice) {
        case 2:  time_management(player); break;
        case 3:  show_character_card(player); break;
        case 4:  show_inventory(player); break;
        case 5:  change_item(player); break;
        case 6:  clear_cell(player); break;
        case 7:  search_unique_items(player); break;
        case 8:  search_item(player); break;
        case 9:  write_diary(player); break;
        case 10: parser(); break;
        case 11:
            trip_character(player);
            save_game(player);
            break;
        default:
            printf("Такого пункта меню нет.\n");
            break;
        }
    }

    if (player != NULL) {
        show_stats(player);
        printf("Память структуры игрока по адресу %p освобождена\n", (void*)player);
        free(player);
    }
    else {
        printf("Выход из игры. Персонаж не был создан.\n");
    }

    return 0;
}