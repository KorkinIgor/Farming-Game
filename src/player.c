#define _CRT_SECURE_NO_WARNINGS
#include "player.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Массив с названиями достижений для вывода
const char* ACH_NAMES[MAX_ACHIEVEMENTS] = {
    "Первая кровь (Убить 1 монстра)",
    "Лесоповал (Срубить 20 деревьев)",
    "Спелеолог (Спуститься на 5-й этаж)",
    "Богач (Накопить 500 золота)",
    "Камнедробитель (Разбить 20 камней)",
    "Травник (Собрать 10 аптечек)",
    "Глубокий спуск (Спуститься на 10-й этаж)",
    "Путешественник (Сделать 1000 шагов)",
    "Охотник на монстров (Убить 10 монстров)",
    "Дровосек-мастер (Срубить 50 деревьев)"
};

void init_player(Player* player) {
    player->current_day = 1;
    player->current_hour = 8;
    player->health = 100;
    player->max_health = 100;
    player->stamina = 50;
    player->max_stamina = 50;
    player->gold = 0;
    player->attack = 5;
    player->defense = 2;
    player->profession = miner;
    player->x = 0;
    player->y = 0;
    player->name[0] = '\0';

    int default_inv[MAX_INVENTORY] = { 1, 2, 2, 2, 3, 3, 4, 6, 0, 0 };
    for (int i = 0; i < MAX_INVENTORY; i++) {
        player->inventory[i] = default_inv[i];
    }

    player->stats.total_steps = 0;
    player->stats.trees_cut = 0;
    player->stats.rocks_mined = 0;
    player->stats.heals_collected = 0;
    player->stats.monsters_killed = 0;
    player->stats.max_depth = 0;
    player->stats.max_damage_dealt = 0;
    player->stats.max_damage_taken = 0;
    player->stats.min_floor_time = 999999.0;
    player->stats.total_time_played = 0;

    // Обнуляем достижения при создании нового персонажа
    for (int i = 0; i < MAX_ACHIEVEMENTS; i++) {
        player->achievements[i] = false;
    }
}

void check_achievements(Player* player, char* message) {
    // 0. Первая кровь
    if (!player->achievements[0] && player->stats.monsters_killed >= 1) {
        player->achievements[0] = true;
        player->gold += 50;
        sprintf(message, "ВЫПОЛНЕН КВЕСТ: %s! Награда: +50 золота.", ACH_NAMES[0]);
    }
    // 1. Лесоповал
    else if (!player->achievements[1] && player->stats.trees_cut >= 20) {
        player->achievements[1] = true;
        player->gold += 100;
        sprintf(message, "ВЫПОЛНЕН КВЕСТ: %s! Награда: +100 золота.", ACH_NAMES[1]);
    }
    // 2. Спелеолог
    else if (!player->achievements[2] && player->stats.max_depth >= 5) {
        player->achievements[2] = true;
        player->gold += 150;
        sprintf(message, "ВЫПОЛНЕН КВЕСТ: %s! Награда: +150 золота.", ACH_NAMES[2]);
    }
    // 3. Богач
    else if (!player->achievements[3] && player->gold >= 500) {
        player->achievements[3] = true;
        player->gold += 250;
        sprintf(message, "ВЫПОЛНЕН КВЕСТ: %s! Награда: +250 золота.", ACH_NAMES[3]);
    }
    // 4. Камнедробитель
    else if (!player->achievements[4] && player->stats.rocks_mined >= 20) {
        player->achievements[4] = true;
        player->gold += 100;
        sprintf(message, "ВЫПОЛНЕН КВЕСТ: %s! Награда: +100 золота.", ACH_NAMES[4]);
    }
    // 5. Травник
    else if (!player->achievements[5] && player->stats.heals_collected >= 10) {
        player->achievements[5] = true;
        player->gold += 100;
        sprintf(message, "ВЫПОЛНЕН КВЕСТ: %s! Награда: +100 золота.", ACH_NAMES[5]);
    }
    // 6. Глубокий спуск
    else if (!player->achievements[6] && player->stats.max_depth >= 10) {
        player->achievements[6] = true;
        player->gold += 300;
        sprintf(message, "ВЫПОЛНЕН КВЕСТ: %s! Награда: +300 золота.", ACH_NAMES[6]);
    }
    // 7. Путешественник
    else if (!player->achievements[7] && player->stats.total_steps >= 1000) {
        player->achievements[7] = true;
        player->gold += 150;
        sprintf(message, "ВЫПОЛНЕН КВЕСТ: %s! Награда: +150 золота.", ACH_NAMES[7]);
    }
    // 8. Охотник на монстров
    else if (!player->achievements[8] && player->stats.monsters_killed >= 10) {
        player->achievements[8] = true;
        player->gold += 200;
        sprintf(message, "ВЫПОЛНЕН КВЕСТ: %s! Награда: +200 золота.", ACH_NAMES[8]);
    }
    // 9. Дровосек-мастер
    else if (!player->achievements[9] && player->stats.trees_cut >= 50) {
        player->achievements[9] = true;
        player->gold += 300;
        sprintf(message, "ВЫПОЛНЕН КВЕСТ: %s! Награда: +300 золота.", ACH_NAMES[9]);
    }
}

const char* get_profession_name(Profession prof) {
    switch (prof) {
    case miner:  return "Шахтер";
    case scout:  return "Разведчик";
    case banker: return "Банкир";
    default:     return "Неизвестно";
    }
}

void choose_profession(Player* player) {
    printf("\nВыберите профессию:\n");
    printf("0 - Шахтер (Больше здоровья)\n");
    printf("1 - Разведчик (Больше выносливости)\n");
    printf("2 - Банкир (Больше стартового золота)\n");
    printf("> ");

    int choice;
    if (scanf("%d", &choice) != 1 || choice < 0 || choice > 2) {
        printf("Неверный ввод! По умолчанию выбран Шахтер.\n");
        cell_cleaning();
        player->profession = miner;
    }
    else {
        player->profession = (Profession)choice;
    }

    switch (player->profession) {
    case miner:
        player->max_health += 20;
        player->health = player->max_health;
        break;
    case scout:
        player->max_stamina += 20;
        player->stamina = player->max_stamina;
        break;
    case banker:
        player->gold += 100;
        break;
    }
    printf("Вы выбрали: %s\n", get_profession_name(player->profession));
}

void record_file(Player* player) {
    const char* default_names[] = { "пусто", "дерево", "камень", "семена", "ножницы", "сено", "мотыга", "золото", "железо", "навоз" };
    FILE* file = fopen("data/items.txt", "r");

    if (file == NULL) {
        printf("Файл items.txt не найден!\nЗагружены стандартные названия.\n");
        for (int i = 0; i < MAX_ITEMS_COUNT; ++i) {
            strncpy(player->index_item_array[i], default_names[i], MAX_ITEM_NAME - 1);
            player->index_item_array[i][MAX_ITEM_NAME - 1] = '\0';
        }
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        int id;
        char name[MAX_ITEM_NAME];
        if (sscanf(line, "%d %s", &id, name) == 2) {
            if (id >= 0 && id < MAX_ITEMS_COUNT) {
                strncpy(player->index_item_array[id], name, MAX_ITEM_NAME - 1);
                player->index_item_array[id][MAX_ITEM_NAME - 1] = '\0';
            }
        }
    }
    fclose(file);
}

void input_player_name(Player* player) {
    printf("Укажите имя вашего фермера: \n");
    fgets(player->name, sizeof(player->name), stdin);
    size_t size_name = strlen(player->name);

    if (size_name > 0 && player->name[size_name - 1] == '\n') {
        player->name[size_name - 1] = '\0';
    }

    if (strlen(player->name) == 0) {
        printf("Имя не может быть пустым! Попробуйте снова.\n");
        input_player_name(player);
    }
}

void write_diary(Player* player) {
    FILE* file = fopen("data/diary.txt", "a");
    if (file) {
        fprintf(file, "Игрок: %s (%s) | День: %d | Время: %d:00\n",
            player->name, get_profession_name(player->profession),
            player->current_day, player->current_hour);
        fprintf(file, "Здоровье: %d/%d | Золото: %d\n", player->health, player->max_health, player->gold);
        for (int i = 0; i < MAX_INVENTORY; i++) {
            fprintf(file, "Слот %d: %s\n", i, player->index_item_array[player->inventory[i]]);
        }
        fclose(file);
        printf("Записано в дневник!\n");
    }
}

void search_item(Player* player) {
    cell_cleaning();
    char search_name[MAX_NAME_LENGTH];
    printf("Введите название предмета: ");
    fgets(search_name, sizeof(search_name), stdin);
    size_t len = strlen(search_name);
    if (len > 0 && search_name[len - 1] == '\n') search_name[len - 1] = '\0';

    int repeats = 0;
    for (int i = 0; i < MAX_INVENTORY; i++) {
        if (strcmp(search_name, player->index_item_array[player->inventory[i]]) == 0) {
            repeats++;
            printf("Найдено в слоте: %d\n", i);
        }
    }
    if (repeats == 0) printf("Такого предмета нет.\n");
}

void work(Player* player) {
    printf("Сколько часов вы хотите поработать?: ");
    int working_hours;
    if (scanf("%d", &working_hours) == 1 && working_hours > 0) {
        player->current_hour += working_hours;
        while (player->current_hour >= HOURS_IN_DAY) {
            player->current_day += 1;
            player->current_hour -= HOURS_IN_DAY;
        }
    }
    else {
        cell_cleaning();
    }
}

void show_character_card(Player* player) {
    time_t now = time(NULL);
    struct tm* localTime = localtime(&now);

    printf("\n=== %s ===\n", player->name);
    printf("Профессия: %s\n", get_profession_name(player->profession));
    printf("HP: %d/%d | Выносливость: %d/%d | Золото: %d\n",
        player->health, player->max_health,
        player->stamina, player->max_stamina,
        player->gold);
    printf("--- Инвентарь ---\n");
    for (int i = 0; i < MAX_INVENTORY; i++) {
        printf("Слот %d: %s\n", i, player->index_item_array[player->inventory[i]]);
    }
    printf("\nРеальное время на компьютере:\n");
    printf("%02d.%02d.%d\n", localTime->tm_mday, localTime->tm_mon + 1, localTime->tm_year + 1900);
    printf("%02d:%02d:%02d\n", localTime->tm_hour, localTime->tm_min, localTime->tm_sec);
}

void time_management(Player* player) {
    bool in_time_menu = true;
    while (in_time_menu) {
        printf("\n--- Управление временем ---\n");
        printf("1 - Посмотреть на часы\n");
        printf("2 - Пропустить время (Ждать)\n");
        printf("3 - Отдых (Лечь спать)\n");
        printf("0 - Вернуться в главное меню\n");
        printf("> ");

        int choice;
        if (scanf("%d", &choice) != 1) {
            cell_cleaning();
            continue;
        }

        switch (choice) {
        case 1:
            printf("\nТекущее время -> День: %d, Время: %02d:00\n", player->current_day, player->current_hour);
            break;
        case 2: {
            printf("Сколько часов вы хотите пропустить? (от 1): ");
            int hours_to_skip;
            if (scanf("%d", &hours_to_skip) != 1 || hours_to_skip < 1) {
                printf("Ошибка: нужно ввести целое число больше 0.\n");
                cell_cleaning();
                break;
            }
            long long total_hours = (long long)player->current_day * HOURS_IN_DAY + player->current_hour;
            long long next_2am;
            if (player->current_hour < 2) {
                next_2am = (long long)player->current_day * HOURS_IN_DAY + 2;
            }
            else {
                next_2am = (long long)(player->current_day + 1) * HOURS_IN_DAY + 2;
            }
            long long target_total_hours = total_hours + hours_to_skip;

            if (target_total_hours > next_2am) {
                printf("Нельзя! Ночью фермер должен спать. До 02:00 ночи можно подождать максимум %lld ч.\n", next_2am - total_hours);
            }
            else {
                player->current_day = target_total_hours / HOURS_IN_DAY;
                player->current_hour = target_total_hours % HOURS_IN_DAY;
                printf("Вы подождали %d ч. Текущее время -> День: %d, Время: %02d:00\n", hours_to_skip, player->current_day, player->current_hour);
            }
            break;
        }
        case 3:
            player->current_day++;
            player->current_hour = 8;
            player->health = player->max_health;
            player->stamina = player->max_stamina;
            printf("\nВы отлично выспались! Наступил День: %d, Время: 08:00\n", player->current_day);
            break;
        case 0:
            in_time_menu = false;
            break;
        default:
            printf("Такого пункта нет.\n");
            break;
        }
    }
}

void change_item(Player* player) {
    printf("Укажите индекс слота (0-%d): ", MAX_INVENTORY - 1);
    int slot_index, item_index;
    if (scanf("%d", &slot_index) == 1) {
        printf("Укажите индекс нового предмета (0-%d): ", MAX_ITEMS_COUNT - 1);
        if (scanf("%d", &item_index) == 1) {
            if ((slot_index >= 0 && slot_index < MAX_INVENTORY) && (item_index >= 0 && item_index < MAX_ITEMS_COUNT)) {
                player->inventory[slot_index] = item_index;
                printf("Предмет заменен.\n");
            }
            else {
                printf("Некорректный индекс.\n");
            }
        }
        else cell_cleaning();
    }
    else cell_cleaning();
}

void clear_cell(Player* player) {
    printf("Укажите номер слота для очистки (0-%d): ", MAX_INVENTORY - 1);
    int slot;
    if (scanf("%d", &slot) == 1) {
        if (slot >= 0 && slot < MAX_INVENTORY) {
            player->inventory[slot] = 0;
            printf("Слот очищен.\n");
        }
        else {
            printf("Некорректный слот.\n");
        }
    }
    else cell_cleaning();
}

void search_unique_items(Player* player) {
    int unique_check[MAX_INVENTORY] = { 0 };
    for (int i = 0; i < MAX_INVENTORY; i++) {
        if (player->inventory[i] != 0) {
            int counter = 0;
            for (int j = 0; j < MAX_INVENTORY; j++) {
                if (unique_check[j] != player->inventory[i]) counter++;
                else break;
            }
            if (counter == MAX_INVENTORY) unique_check[i] = player->inventory[i];
        }
    }
    printf("--- Уникальные предметы ---\n");
    for (int i = 0; i < MAX_INVENTORY; i++) {
        if (unique_check[i] != 0) {
            int count_item = 0;
            for (int j = 0; j < MAX_INVENTORY; j++) {
                if (player->inventory[j] == unique_check[i]) count_item++;
            }
            printf("%s: %d шт.\n", player->index_item_array[unique_check[i]], count_item);
        }
    }
}

void show_inventory(Player* player) {
    printf("\n--- Инвентарь ---\n");
    for (int i = 0; i < MAX_INVENTORY; i++) {
        printf("Слот %d: %s\n", i, player->index_item_array[player->inventory[i]]);
    }
    printf("-----------------\n");
}

void create_or_reset_player(Player** player_ptr) {
    if (*player_ptr != NULL) {
        char confirm;
        printf("Пересоздать персонажа %s? (y/n): ", (*player_ptr)->name);
        scanf(" %c", &confirm);

        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        if (confirm == 'y' || confirm == 'Y') {
            printf("Память структуры игрока по адресу %p освобождена\n", (void*)(*player_ptr));
            free(*player_ptr);
            *player_ptr = NULL;
        }
        else {
            printf("Создание отменено.\n");
            return;
        }
    }

    *player_ptr = (Player*)malloc(sizeof(Player));
    if (*player_ptr == NULL) {
        printf("Ошибка выделения памяти!\n");
        return;
    }

    init_player(*player_ptr);
    record_file(*player_ptr);
    input_player_name(*player_ptr);
    choose_profession(*player_ptr);
    printf("Персонаж успешно создан!\n");
}

void show_stats(Player* player) {
    printf("\n=== СТАТИСТИКА ИГРОКА: %s ===\n", player->name);
    printf("Сделано шагов: %d\n", player->stats.total_steps);
    printf("Срублено деревьев: %d\n", player->stats.trees_cut);
    printf("Добыто камней: %d\n", player->stats.rocks_mined);
    printf("Собрано аптечек: %d\n", player->stats.heals_collected);
    printf("Побеждено монстров: %d\n", player->stats.monsters_killed);
    printf("Максимальная глубина: Этаж %d\n", player->stats.max_depth);
    printf("Макс. нанесенный урон: %d\n", player->stats.max_damage_dealt);
    printf("Макс. полученный урон: %d\n", player->stats.max_damage_taken);

    if (player->stats.min_floor_time < 999999.0) {
        printf("Рекорд скорости этажа: %.1f сек.\n", player->stats.min_floor_time);
    }
    else {
        printf("Рекорд скорости этажа: -\n");
    }

    int hours = (int)player->stats.total_time_played / 3600;
    int minutes = ((int)player->stats.total_time_played % 3600) / 60;
    int seconds = (int)player->stats.total_time_played % 60;
    printf("Общее время в игре: %dч %dм %dс\n", hours, minutes, seconds);

    printf("\n--- ДОСТИЖЕНИЯ ---\n");
    int unlocked_count = 0;
    for (int i = 0; i < MAX_ACHIEVEMENTS; i++) {
        if (player->achievements[i]) {
            printf("[x] %s\n", ACH_NAMES[i]);
            unlocked_count++;
        }
        else {
            printf("[ ] %s\n", ACH_NAMES[i]);
        }
    }
    printf("Открыто %d из %d.\n", unlocked_count, MAX_ACHIEVEMENTS);
    printf("==========================\n");
}

void save_game(Player* player) {
    if (player == NULL) return;
    FILE* file = fopen("data/save.txt", "w");
    if (!file) {
        printf("Ошибка: Не удалось создать файл сохранения!\n");
        return;
    }

    fprintf(file, "%s\n%d\n%d\n%d\n%d\n%d\n%d\n%d\n%d\n%d\n%d\n%d\n",
        player->name, player->profession, player->current_day, player->current_hour,
        player->health, player->max_health, player->stamina, player->max_stamina,
        player->gold, player->attack, player->defense, player->x);
    fprintf(file, "%d\n", player->y);

    fprintf(file, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%d\n%lf\n%lf\n",
        player->stats.total_steps, player->stats.trees_cut, player->stats.rocks_mined,
        player->stats.heals_collected, player->stats.monsters_killed, player->stats.max_depth,
        player->stats.max_damage_dealt, player->stats.max_damage_taken,
        player->stats.min_floor_time, player->stats.total_time_played);

    for (int i = 0; i < MAX_INVENTORY; i++) {
        fprintf(file, "%d ", player->inventory[i]);
    }
    fprintf(file, "\n");

    for (int i = 0; i < MAX_ACHIEVEMENTS; i++) {
        fprintf(file, "%d ", player->achievements[i] ? 1 : 0);
    }
    fprintf(file, "\n");

    fclose(file);
    printf("Игра успешно сохранена в текстовый файл!\n");
}

bool load_game(Player** player_ptr, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        return false;
    }

    if (*player_ptr != NULL) {
        printf("Освобождение памяти текущего персонажа по адресу %p...\n", (void*)*player_ptr);
        free(*player_ptr);
        *player_ptr = NULL;
    }

    *player_ptr = (Player*)malloc(sizeof(Player));
    if (*player_ptr == NULL) {
        fclose(file);
        return false;
    }

    if (fgets((*player_ptr)->name, MAX_NAME_LENGTH, file) == NULL) {
        free(*player_ptr); *player_ptr = NULL; fclose(file); return false;
    }
    (*player_ptr)->name[strcspn((*player_ptr)->name, "\n")] = 0;

    int read_check = 0;
    read_check += fscanf(file, "%d", &(*player_ptr)->profession);
    read_check += fscanf(file, "%d", &(*player_ptr)->current_day);
    read_check += fscanf(file, "%d", &(*player_ptr)->current_hour);
    read_check += fscanf(file, "%d", &(*player_ptr)->health);
    read_check += fscanf(file, "%d", &(*player_ptr)->max_health);
    read_check += fscanf(file, "%d", &(*player_ptr)->stamina);
    read_check += fscanf(file, "%d", &(*player_ptr)->max_stamina);
    read_check += fscanf(file, "%d", &(*player_ptr)->gold);
    read_check += fscanf(file, "%d", &(*player_ptr)->attack);
    read_check += fscanf(file, "%d", &(*player_ptr)->defense);
    read_check += fscanf(file, "%d", &(*player_ptr)->x);
    read_check += fscanf(file, "%d", &(*player_ptr)->y);

    read_check += fscanf(file, "%d", &(*player_ptr)->stats.total_steps);
    read_check += fscanf(file, "%d", &(*player_ptr)->stats.trees_cut);
    read_check += fscanf(file, "%d", &(*player_ptr)->stats.rocks_mined);
    read_check += fscanf(file, "%d", &(*player_ptr)->stats.heals_collected);
    read_check += fscanf(file, "%d", &(*player_ptr)->stats.monsters_killed);
    read_check += fscanf(file, "%d", &(*player_ptr)->stats.max_depth);
    read_check += fscanf(file, "%d", &(*player_ptr)->stats.max_damage_dealt);
    read_check += fscanf(file, "%d", &(*player_ptr)->stats.max_damage_taken);
    read_check += fscanf(file, "%lf", &(*player_ptr)->stats.min_floor_time);
    read_check += fscanf(file, "%lf", &(*player_ptr)->stats.total_time_played);

    for (int i = 0; i < MAX_INVENTORY; i++) {
        read_check += fscanf(file, "%d", &(*player_ptr)->inventory[i]);
    }

    int temp_ach;
    for (int i = 0; i < MAX_ACHIEVEMENTS; i++) {
        read_check += fscanf(file, "%d", &temp_ach);
        (*player_ptr)->achievements[i] = (bool)temp_ach;
    }

    fclose(file);

    if (read_check < 42) {
        printf("Ошибка: Файл сохранения поврежден!\n");
        free(*player_ptr); *player_ptr = NULL;
        return false;
    }

    record_file(*player_ptr);
    printf("Персонаж успешно загружен!\n");
    return true;
}