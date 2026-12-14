#define _CRT_SECURE_NO_WARNINGS
#include "map.h"
#include "utils.h"
#include "entity.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

const double SCALING_FACTOR = 1.5;

void move_menu(void) {
    printf("\nW - вверх | S - вниз | A - влево | D - направо | Q - выйти (если стоите на U)\n");
    printf("Для добычи или боя попытайтесь пройти в клетку с объектом (T, R, +, M).\n");
}

void show_map(const Map* map) {
    for (int i = 0; i < map->height; ++i) {
        for (int j = 0; j < map->width; ++j) {
            printf("%c ", map->grid[i][j]);
        }
        printf("\n");
    }
}

bool is_wall(const Map* map, int pos_y, int pos_x) {
    if (pos_y < 0 || pos_y >= map->height || pos_x < 0 || pos_x >= map->width) return true;
    if (map->grid[pos_y][pos_x] == CELL_WALL) return true;
    return false;
}

void trip_character(Player* player) {
    bool in_trip = true;
    bool is_fall = false;

    time_t trip_start_time = time(NULL);
    time_t floor_start_time = time(NULL);

    Map* map = (Map*)malloc(sizeof(Map));
    map->floor_count = 1;
    map->floor_reward = 50;

    while (in_trip) {
        if (map->floor_count > player->stats.max_depth) {
            player->stats.max_depth = map->floor_count;
        }

        map->height = rand() % MAP_MAX_SIZE + MAP_MIN_SIZE;
        map->width = rand() % MAP_MAX_SIZE + MAP_MIN_SIZE;

        map->grid = (char**)malloc(map->height * sizeof(char*));
        map->fragile_floor = (bool**)malloc(map->height * sizeof(bool*));

        for (int i = 0; i < map->height; ++i) {
            map->grid[i] = (char*)malloc(map->width * sizeof(char));
            map->fragile_floor[i] = (bool*)malloc(map->width * sizeof(bool));
            for (int j = 0; j < map->width; j++) {
                map->fragile_floor[i][j] = false;
            }
        }

        for (int i = 0; i < map->height; ++i) {
            for (int j = 0; j < map->width; ++j) {
                if (i == 0 || i == map->height - 1 || j == 0 || j == map->width - 1) {
                    map->grid[i][j] = CELL_WALL;
                }
                else {
                    int prob = rand() % 101;
                    if (prob > 20) {
                        if (rand() % 101 < 11) map->fragile_floor[i][j] = true;
                        map->grid[i][j] = CELL_EMPTY;
                    }
                    else {
                        map->grid[i][j] = CELL_WALL;
                    }
                }
            }
        }

        player->x = rand() % (map->width - 2) + 1;
        player->y = rand() % (map->height - 2) + 1;
        map->grid[player->y][player->x] = CELL_PLAYER;

        int d_x, d_y;
        do { d_x = rand() % (map->width - 2) + 1; d_y = rand() % (map->height - 2) + 1; } while (d_y == player->y && d_x == player->x);
        map->grid[d_y][d_x] = CELL_DOOR;

        if (!is_fall) {
            int u_x, u_y;
            do { u_x = rand() % (map->width - 2) + 1; u_y = rand() % (map->height - 2) + 1; } while (map->grid[u_y][u_x] == CELL_DOOR || map->grid[u_y][u_x] == CELL_PLAYER);
            map->grid[u_y][u_x] = CELL_EXIT;
        }

        int max_entities = (map->width * map->height) * 0.15;
        map->entities = (Entity*)malloc(max_entities * sizeof(Entity));
        map->entity_count = 0;

        for (int i = 0; i < max_entities; ++i) {
            int ex, ey;
            int attempts = 0;
            bool place_found = false;

            do {
                ex = rand() % (map->width - 2) + 1;
                ey = rand() % (map->height - 2) + 1;
                attempts++;
                if (map->grid[ey][ex] == CELL_EMPTY) { place_found = true; break; }
            } while (attempts < 100);

            if (!place_found) continue;

            Entity ent; ent.x = ex; ent.y = ey;
            int r = rand() % 100;
            int scale = (int)(map->floor_count * SCALING_FACTOR);
            if (scale < 1) scale = 1;

            if (r < 35) {
                ent.type = ENT_TREE; ent.max_hp = 10 * scale; ent.hp = ent.max_hp; ent.attack = 0; ent.defense = 0; ent.drop_item_id = 1; map->grid[ey][ex] = 'T';
            }
            else if (r < 65) {
                ent.type = ENT_ROCK; ent.max_hp = 15 * scale; ent.hp = ent.max_hp; ent.attack = 0; ent.defense = 0; ent.drop_item_id = 2; map->grid[ey][ex] = 'R';
            }
            else if (r < 80) {
                ent.type = ENT_HEAL; ent.max_hp = 1; ent.hp = 1; ent.attack = 0; ent.defense = 0; ent.drop_item_id = 0; map->grid[ey][ex] = '+';
            }
            else {
                ent.type = ENT_MONSTER; ent.max_hp = 20 * scale; ent.hp = ent.max_hp; ent.attack = 3 * scale; ent.defense = 1 * scale; ent.drop_item_id = 0; map->grid[ey][ex] = 'M';
            }
            map->entities[map->entity_count] = ent;
            map->entity_count++;
        }

        char last_char = CELL_EMPTY;
        char last_message[256] = "Вы вошли в подземелье. Найдите дверь (D) или выход (U).";
        bool end_sub_trip = false;

        while (!end_sub_trip) {
            system("cls");
            show_map(map);

            printf("HP:%d/%d| Выносливость:%d/%d| Золото:%d| Этаж:%d| Время:%d\n",
                player->health, player->max_health, player->stamina, player->max_stamina,
                player->gold, map->floor_count, player->current_hour);
            printf("Последнее событие: %s\n", last_message);
            move_menu();

            char move_step;
            printf("Ходите: ");
            scanf(" %c", &move_step);

            int c;
            while ((c = getchar()) != '\n' && c != EOF);

            int next_x = player->x;
            int next_y = player->y;
            if (move_step == 'A') next_x--;
            else if (move_step == 'W') next_y--;
            else if (move_step == 'S') next_y++;
            else if (move_step == 'D') next_x++;
            else if (move_step == 'Q' && last_char == CELL_EXIT) {
                end_sub_trip = true; in_trip = false;
                strcpy(last_message, "Вы успешно покинули локацию!");
            }

            if (!is_wall(map, next_y, next_x)) {
                char target_cell = map->grid[next_y][next_x];

                if (target_cell == 'T' || target_cell == 'R' || target_cell == '+' || target_cell == 'M') {
                    for (int i = 0; i < map->entity_count; i++) {
                        if (map->entities[i].x == next_x && map->entities[i].y == next_y && map->entities[i].hp > 0) {
                            Entity* target = &map->entities[i];
                            if (target->type != ENT_HEAL) player->stamina -= 2;

                            if (target->type == ENT_TREE || target->type == ENT_ROCK) {
                                int dmg = player->attack - (target->defense / 2);
                                if (dmg < 1) dmg = 1;
                                target->hp -= dmg;

                                if (dmg > player->stats.max_damage_dealt) player->stats.max_damage_dealt = dmg;
                                sprintf(last_message, "Вы ударили объект на %d урона. Осталось HP: %d", dmg, target->hp > 0 ? target->hp : 0);

                                if (target->hp <= 0) {
                                    int empty_slot = -1;
                                    for (int s = 0; s < MAX_INVENTORY; s++) {
                                        if (player->inventory[s] == 0) { empty_slot = s; break; }
                                    }
                                    if (empty_slot != -1) {
                                        player->inventory[empty_slot] = target->drop_item_id;
                                        sprintf(last_message, "Вы разбили объект и получили: %s", player->index_item_array[target->drop_item_id]);

                                        if (target->type == ENT_TREE) player->stats.trees_cut++;
                                        if (target->type == ENT_ROCK) player->stats.rocks_mined++;
                                    }
                                    else {
                                        strcpy(last_message, "Рюкзак полон! Ресурс пропал.");
                                    }
                                    map->grid[target->y][target->x] = CELL_EMPTY;
                                }
                            }
                            else if (target->type == ENT_HEAL) {
                                map->grid[player->y][player->x] = last_char;
                                last_char = map->fragile_floor[next_y][next_x] ? CELL_FRAGILE : CELL_EMPTY;
                                map->grid[next_y][next_x] = CELL_PLAYER;
                                player->x = next_x; player->y = next_y;

                                player->health += 20;
                                if (player->health > player->max_health) player->health = player->max_health;
                                player->stamina += 10;
                                if (player->stamina > player->max_stamina) player->stamina = player->max_stamina;

                                player->stats.heals_collected++;
                                sprintf(last_message, "Вы съели целебный куст! HP: %d, Выносливость: %d", player->health, player->stamina);
                                target->hp = 0;
                            }
                            else if (target->type == ENT_MONSTER) {
                                int dmg_to_monster = player->attack - (target->defense / 2);
                                if (dmg_to_monster < 1) dmg_to_monster = 1;
                                target->hp -= dmg_to_monster;

                                int dmg_to_player = target->attack - (player->defense / 2);
                                if (dmg_to_player < 1) dmg_to_player = 1;
                                player->health -= dmg_to_player;

                                if (dmg_to_monster > player->stats.max_damage_dealt) player->stats.max_damage_dealt = dmg_to_monster;
                                if (dmg_to_player > player->stats.max_damage_taken) player->stats.max_damage_taken = dmg_to_player;

                                sprintf(last_message, "Вы нанесли %d урона. Монстр нанес вам %d урона.", dmg_to_monster, dmg_to_player);

                                if (target->hp <= 0) {
                                    player->gold += 50;
                                    player->stats.monsters_killed++;
                                    strcat(last_message, " Монстр повержен (+50 золота)!");

                                    if (rand() % 100 < 40) {
                                        int empty_slot = -1;
                                        for (int s = 0; s < MAX_INVENTORY; s++) {
                                            if (player->inventory[s] == 0) { empty_slot = s; break; }
                                        }
                                        if (empty_slot != -1) {
                                            int trophy_id = 8;
                                            player->inventory[empty_slot] = trophy_id;
                                            char trophy_msg[128];
                                            sprintf(trophy_msg, " Выпал трофей: %s!", player->index_item_array[trophy_id]);
                                            strcat(last_message, trophy_msg);
                                        }
                                    }
                                    map->grid[target->y][target->x] = CELL_EMPTY;
                                }

                                if (player->health <= 0) {
                                    strcpy(last_message, "Вы погибли в бою!");
                                    end_sub_trip = true; in_trip = false;
                                }
                            }
                            break;
                        }
                    }
                }
                else {
                    map->grid[player->y][player->x] = last_char;
                    last_char = map->grid[next_y][next_x];
                    map->grid[next_y][next_x] = CELL_PLAYER;
                    player->x = next_x; player->y = next_y;

                    bool lose_stamina = true;
                    if (player->profession == miner && rand() % 100 < 50) lose_stamina = false;
                    if (lose_stamina) player->stamina--;

                    player->stats.total_steps++;
                    strcpy(last_message, "Вы сделали шаг.");
                }
            }
            else {
                strcpy(last_message, "Там стена!");
            }

            if (player->stamina < 0) player->stamina = 0;

            if (last_char == CELL_FRAGILE) {
                if (rand() % 101 < 51) {
                    strcpy(last_message, "Пол скрипит...");
                }
                else {
                    is_fall = true; end_sub_trip = true; in_trip = true;
                    strcpy(last_message, "Вы провалились! Этаж не засчитан.");
                }
            }
            if (last_char == CELL_EMPTY && map->fragile_floor[player->y][player->x]) {
                strcpy(last_message, "Осторожно, скрипучий пол!");
                last_char = CELL_FRAGILE;
            }

            if (last_char == CELL_DOOR) {
                map->floor_count++;
                player->current_hour += 1;
                player->stamina -= 5;

                time_t floor_end_time = time(NULL);
                double time_taken = difftime(floor_end_time, floor_start_time);
                if (time_taken < player->stats.min_floor_time) player->stats.min_floor_time = time_taken;
                floor_start_time = time(NULL);

                int reward = map->floor_reward * map->floor_count;
                if (player->profession == banker) reward *= 2;
                player->gold += reward;

                is_fall = false; end_sub_trip = true; in_trip = true;
                sprintf(last_message, "Вы спустились на этаж %d! +%d золота.", map->floor_count, reward);
            }

            if (player->stamina <= 0 || player->current_hour == 2) {
                player->gold /= 2;
                player->current_day++;
                player->current_hour = 8;
                strcpy(last_message, "Обморок! Экстренная эвакуация, вы потеряли половину золота.");
                end_sub_trip = true; in_trip = false;
            }

            // ==========================================
            // ПРОВЕРКА ДОСТИЖЕНИЙ И ИХ ВЫВОД В HUD
            // ==========================================
            char temp_achievement_msg[256] = "";
            check_achievements(player, temp_achievement_msg);

            if (strlen(temp_achievement_msg) > 0) {
                strcpy(last_message, temp_achievement_msg);
            }
            // ==========================================

            if (!end_sub_trip) show_map(map);
        }

        for (int i = 0; i < map->height; ++i) {
            free(map->grid[i]);
            free(map->fragile_floor[i]);
        }
        free(map->grid);
        free(map->fragile_floor);
        free(map->entities);
    }

    time_t trip_end_time = time(NULL);
    player->stats.total_time_played += difftime(trip_end_time, trip_start_time);

    FILE* diary = fopen("data/diary.txt", "a");
    if (diary) {
        fprintf(diary, "\n--- Отчет о походе ---\n");
        fprintf(diary, "Дата: День %d\n", player->current_day);
        fprintf(diary, "Максимальная глубина: Этаж %d\n", map->floor_count);
        fprintf(diary, "Побеждено монстров: %d\n", player->stats.monsters_killed);
        fprintf(diary, "----------------------\n");
        fclose(diary);

        system("cls");
        printf("=== ПОХОД ЗАВЕРШЕН ===\n");
        printf("Последнее событие: %s\n", player->health <= 0 ? "Вы погибли." : (player->stamina <= 0 ? "Вы потеряли сознание от усталости." : "Вы выбрались наружу."));
        printf("Отчет записан в файл data/diary.txt\n");
        printf("Нажмите Enter, чтобы вернуться в меню...");
        while (getchar() != '\n');
        getchar();
    }

    printf("Память структуры карты по адресу %p освобождена\n", (void*)map);
    free(map);
}