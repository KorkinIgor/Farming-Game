#define _CRT_SECURE_NO_WARNINGS
#include "map.h"
#include "utils.h"
#include "entity.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstdio>
#include <string>
#include <fstream> // Для записи в дневник

using namespace std;

const double SCALING_FACTOR = 1.5;

void move_menu() {
    printf("\nW - вверх | S - вниз | A - влево | D - направо | Q - выйти (если стоите на U)\n");
    printf("Для добычи или боя попытайтесь пройти в клетку с объектом (T, R, +, M).\n");
}

void show_map(const Map* map) {
    for (int i = 0; i < map->height; ++i) {
        for (int j = 0; j < map->width; ++j) {
            cout << map->grid[i][j] << " ";
        }
        cout << "\n";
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
    int trip_resources = 0;
    int trip_monsters = 0;
    int max_floor_reached = 1;

    Map* map = (Map*)malloc(sizeof(Map));
    map->floor_count = 1;
    map->floor_reward = 50;
    string last_message = "Вы вошли в подземелье. Найдите дверь (D) или выход (U).";

    while (in_trip) {
        max_floor_reached = map->floor_count; // Обновляем максимальный этаж

        // Генерация карты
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

        // Заполнение фона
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

        // Установка игрока, двери и выхода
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

        // Генерация сущностей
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
                ent.type = ENT_TREE; ent.max_hp = 10 * scale; ent.hp = ent.max_hp; ent.attack = 0; ent.defense = 0; ent.drop_item_id = 1; ent.crit_chance = 0; ent.dodge_chance = 0; map->grid[ey][ex] = 'T';
            }
            else if (r < 65) {
                ent.type = ENT_ROCK; ent.max_hp = 15 * scale; ent.hp = ent.max_hp; ent.attack = 0; ent.defense = 0; ent.drop_item_id = 2; ent.crit_chance = 0; ent.dodge_chance = 0; map->grid[ey][ex] = 'R';
            }
            else if (r < 80) {
                ent.type = ENT_HEAL; ent.max_hp = 1; ent.hp = 1; ent.attack = 0; ent.defense = 0; ent.drop_item_id = 0;ent.crit_chance = 0; ent.dodge_chance = 0; map->grid[ey][ex] = '+';
            }
            else {
                ent.type = ENT_MONSTER; ent.max_hp = 20 * scale; ent.hp = ent.max_hp; ent.attack = 3 * scale; ent.defense = 1 * scale; ent.drop_item_id = 0; ent.crit_chance = 25; ent.dodge_chance = 25; map->grid[ey][ex] = 'M';
            }
            map->entities[map->entity_count] = ent;
            map->entity_count++;
        }

        char last_char = CELL_EMPTY;
        bool end_sub_trip = false;

        while (!end_sub_trip) {
            //ОТРИСОВКА
            system("cls");
            show_map(map);

            cout << "HP:" << player->health << "/" << player->max_health
                << "| Выносливость:" << player->stamina << "/" << player->max_stamina
                << "| Золото:" << player->gold
                << "| Этаж:" << map->floor_count
                << "| Время:" << player->current_hour << "\n";
            cout << "Последнее событие: " << last_message << "\n";
            move_menu();

            //ВВОД
            char move_step;
            cout << "Ходите: ";
            cin >> move_step;

            if (cin.peek() != '\n' && cin.peek() != EOF) {
                cell_cleaning();
            }
            else {
                int next_x = player->x;
                int next_y = player->y;
                if (move_step == 'A') next_x--;
                else if (move_step == 'W') next_y--;
                else if (move_step == 'S') next_y++;
                else if (move_step == 'D') next_x++;
                else if (move_step == 'Q' && last_char == CELL_EXIT) {
                    end_sub_trip = true;
                    in_trip = false;
                    last_message = "Вы успешно покинули локацию!";
                }

                //ОБНОВЛЕНИ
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
                                    last_message = "Вы ударили объект на " + to_string(dmg) + " урона. Осталось HP: " + to_string(target->hp > 0 ? target->hp : 0);

                                    if (target->hp <= 0) {
                                        int empty_slot = -1;
                                        for (int s = 0; s < MAX_INVENTORY; s++) {
                                            if (player->inventory[s] == 0) { empty_slot = s; break; }
                                        }
                                        if (empty_slot != -1) {
                                            player->inventory[empty_slot] = target->drop_item_id;
                                            last_message += ". Получено: " + string(player->index_item_array[target->drop_item_id]);
                                            trip_resources++; // <--- СЧИТАЕМ РЕСУРС
                                        }
                                        else {
                                            last_message += ". Рюкзак полон!";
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

                                    last_message = "Вы съели целебный куст! HP: " + to_string(player->health) + ", Выносливость: " + to_string(player->stamina);
                                    target->hp = 0;
                                }
                                else if (target->type == ENT_MONSTER) {
                                    int dmg_to_monster;
                                    string message_attack_player;
                                    int r_dodge_chance_monster = rand() % 100;
                                    if (r_dodge_chance_monster <= target->dodge_chance) {
                                        message_attack_player = "Вы не нанесли урона, miss. ";
                                        dmg_to_monster = 0;

                                    }
                                    else {
                                        int r_crit_chance_player = rand() % 100;
                                        if (r_crit_chance_player <= player->crit_chance) {
                                            dmg_to_monster = player->attack*3 - (target->defense / 2);
                                            message_attack_player = "Вам выпал крит! Вы нанесли : " + to_string(dmg_to_monster)+ " урона. ";
                                        }
                                        else{
                                            dmg_to_monster = player->attack - (target->defense / 2);
                                            if (dmg_to_monster < 1) dmg_to_monster = 1;
                                            message_attack_player = "Вы нанесли " + to_string(dmg_to_monster)+ " урона. ";
                                        }
                                    }
                                    target->hp -= dmg_to_monster;
                                    int dmg_to_player;
                                    int r_dodge_chance_player = rand() % 100;
                                    string message_attack_monster;
                                    if (r_dodge_chance_player <= player->dodge_chance) {
                                        dmg_to_player = 0;
                                        message_attack_monster = "Монстру выпал miss, он не нанес урон";
                                    }
                                    else {
                                        int r_crit_chance_monster = rand() % 100;
                                        if (r_crit_chance_monster <= target->crit_chance) {
                                            dmg_to_player = target->attack * 3 - (player->defense / 2);
                                            message_attack_monster = "Монстру выпал крит!он нанес: " + to_string(dmg_to_player) + " урона";
                                        }
                                        else {
                                            dmg_to_player = target->attack - (player->defense / 2);
                                            if (dmg_to_player < 1) dmg_to_player = 1;
                                            message_attack_monster = "Монстр нанес вам " + to_string(dmg_to_player) + " урона";


                                        }
                                    }
                                    player->health -= dmg_to_player;

                                    last_message = message_attack_player + message_attack_monster;

                                    if (target->hp <= 0) {
                                        player->gold += 50;
                                        last_message += ". Монстр повержен (+50 золота)!";
                                        trip_monsters++;

                                        if (rand() % 100 < 40) {
                                            int empty_slot = -1;
                                            for (int s = 0; s < MAX_INVENTORY; s++) {
                                                if (player->inventory[s] == 0) { empty_slot = s; break; }
                                            }
                                            if (empty_slot != -1) {
                                                int trophy_id = 8;
                                                player->inventory[empty_slot] = trophy_id;
                                                last_message += " Выпал трофей: " + string(player->index_item_array[trophy_id]) + "!";
                                                trip_resources++;
                                            }
                                        }
                                        map->grid[target->y][target->x] = CELL_EMPTY;
                                    }

                                    if (player->health <= 0) {
                                        last_message = "Вы погибли в бою!";
                                        end_sub_trip = true;
                                        in_trip = false;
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
                        last_message = "Вы сделали шаг.";
                    }
                }
                else {
                    last_message = "Там стена!";
                }
            }

            if (player->stamina < 0) player->stamina = 0;

            if (last_char == CELL_FRAGILE) {
                if (rand() % 101 < 51) {
                    last_message = "Пол скрипит...";
                }
                else {
                    is_fall = true; end_sub_trip = true; in_trip = true;
                    last_message = "Вы провалились! Этаж не засчитан.";
                }
            }
            if (last_char == CELL_EMPTY && map->fragile_floor[player->y][player->x]) {
                last_message = "Осторожно, скрипучий пол!";
                last_char = CELL_FRAGILE;
            }

            if (last_char == CELL_DOOR) {
                map->floor_count++;
                player->current_hour += 1;
                player->stamina -= 5;
                int reward = map->floor_reward * map->floor_count;
                if (player->profession == banker) reward *= 2;
                player->gold += reward;
                is_fall = false; end_sub_trip = true; in_trip = true;
                last_message = "Вы спустились на этаж " + to_string(map->floor_count) + "! +" + to_string(reward) + " золота.";
            }

            if (player->stamina <= 0 || player->current_hour == 2) {
                player->gold /= 2;
                player->current_day++;
                player->current_hour = 8;
                last_message = "Обморок! Экстренная эвакуация, вы потеряли половину золота.";
                end_sub_trip = true;
                in_trip = false;
            }
        }

        // Очистка памяти этажа
        for (int i = 0; i < map->height; ++i) {
            free(map->grid[i]);
            free(map->fragile_floor[i]);
        }
        free(map->grid);
        free(map->fragile_floor);
        free(map->entities);
    }

    // ЗАПИСЬ В ДНЕВНИК
    ofstream diary("diary.txt", ios::app);
    if (diary.is_open()) {
        diary << "\n--- Отчет о походе ---\n";
        diary << "День: " << player->current_day << "\n";
        diary << "Максимальная глубина: Этаж " << max_floor_reached << "\n";
        diary << "Добыто ресурсов/трофеев: " << trip_resources << "\n";
        diary << "Побеждено монстров: " << trip_monsters << "\n";
        diary << "----------------------\n";
        diary.close();

        system("cls");
        cout << "=== ПОХОД ЗАВЕРШЕН ===\n";
        cout << "Последнее событие: " << (player->health <= 0 ? "Вы погибли." : (player->stamina <= 0 ? "Вы потеряли сознание от усталости." : "Вы выбрались наружу.")) << "\n";
        cout << "Отчет записан в файл diary.txt\n";
        cout << "Нажмите Enter, чтобы вернуться в меню...";
        cin.ignore(); cin.get();
    }

    printf("Память структуры карты по адресу %p освобождена\n", (void*)map);
    free(map);
}