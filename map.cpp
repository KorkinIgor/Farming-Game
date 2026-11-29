#define _CRT_SECURE_NO_WARNINGS
#include "map.h"
#include "utils.h"
#include "entity.h" // Подключаем сущности
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstdio>

using namespace std;

// Коэффициент сложности (чем глубже, тем сильнее монстры и прочнее деревья)
const double SCALING_FACTOR = 1.5;

void move_menu() {
    printf("\nW - вверх | S - вниз | A - влево | D - направо | Q - выйти (если стоите на U)\n");
    printf("Для добычи ресурсов или боя просто попытайтесь пройти в клетку с объектом (T, R, +, M).\n");
}

void show_map(const Map* map) {
    for (int i = 0; i < map->height; ++i) {
        for (int j = 0; j < map->width; ++j) {
            cout << map->grid[i][j] << " ";
        }
        cout << "\n";
    }
}

// Проверяем только стены и выход за границы
bool is_wall(const Map* map, int pos_y, int pos_x) {
    if (pos_y < 0 || pos_y >= map->height || pos_x < 0 || pos_x >= map->width) return true;
    if (map->grid[pos_y][pos_x] == CELL_WALL) return true;
    return false; // Все остальное (земля, объекты, двери) проходимо для взаимодействия
}

void trip_character(Player* player) {
    bool in_trip = true;
    bool is_fall = false;

    // 1. ВЫДЕЛЯЕМ ПАМЯТЬ ПОД СТРУКТУРУ КАРТЫ
    Map* map = (Map*)malloc(sizeof(Map));
    map->floor_count = 1;
    map->floor_reward = 50;

    while (in_trip) {
        system("cls");
        // Генерация размеров для каждого этажа
        map->height = rand() % MAP_MAX_SIZE + MAP_MIN_SIZE;
        map->width = rand() % MAP_MAX_SIZE + MAP_MIN_SIZE;

        // Выделение памяти под сетку текущего этажа
        map->grid = (char**)malloc(map->height * sizeof(char*));
        map->fragile_floor = (bool**)malloc(map->height * sizeof(bool*));

        for (int i = 0; i < map->height; ++i) {
            map->grid[i] = (char*)malloc(map->width * sizeof(char));
            map->fragile_floor[i] = (bool*)malloc(map->width * sizeof(bool));
            for (int j = 0; j < map->width; j++) {
                map->fragile_floor[i][j] = false;
            }
        }

        // Заполнение фона (стены и пустые клетки)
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
                        map->grid[i][j] = CELL_WALL; // Внутренние стены
                    }
                }
            }
        }

        // Установка игрока
        player->x = rand() % (map->width - 2) + 1;
        player->y = rand() % (map->height - 2) + 1;
        map->grid[player->y][player->x] = CELL_PLAYER;

        // Установка двери
        int d_x, d_y;
        do {
            d_x = rand() % (map->width - 2) + 1;
            d_y = rand() % (map->height - 2) + 1;
        } while (d_y == player->y && d_x == player->x);
        map->grid[d_y][d_x] = CELL_DOOR;

        // Установка выхода
        if (!is_fall) {
            int u_x, u_y;
            do {
                u_x = rand() % (map->width - 2) + 1;
                u_y = rand() % (map->height - 2) + 1;
            } while (map->grid[u_y][u_x] == CELL_DOOR || map->grid[u_y][u_x] == CELL_PLAYER);
            map->grid[u_y][u_x] = CELL_EXIT;
        }

        // ГЕНЕРАЦИЯ СУЩНОСТЕЙ
        int max_entities = (map->width * map->height) * 0.15;
        map->entities = (Entity*)malloc(max_entities * sizeof(Entity));
        map->entity_count = 0;

        for (int i = 0; i < max_entities; ++i) {
            int ex, ey;
            int attempts = 0;
            bool place_found = false;

            // Защита от бесконечного цикла (если карта переполнена)
            do {
                ex = rand() % (map->width - 2) + 1;
                ey = rand() % (map->height - 2) + 1;
                attempts++;
                if (map->grid[ey][ex] == CELL_EMPTY) {
                    place_found = true;
                    break;
                }
            } while (attempts < 100);

            if (!place_found) continue; // Если не нашли места, пропускаем

            Entity ent;
            ent.x = ex;
            ent.y = ey;

            int r = rand() % 100;
            // Множитель силы зависит от этажа
            int scale = (int)(map->floor_count * SCALING_FACTOR);
            if (scale < 1) scale = 1;

            if (r < 35) {
                ent.type = ENT_TREE;
                ent.max_hp = 10 * scale;
                ent.hp = ent.max_hp;
                ent.attack = 0; ent.defense = 0;
                ent.drop_item_id = 1; // ID дерева
                map->grid[ey][ex] = 'T';
            }
            else if (r < 65) {
                ent.type = ENT_ROCK;
                ent.max_hp = 15 * scale;
                ent.hp = ent.max_hp;
                ent.attack = 0; ent.defense = 0;
                ent.drop_item_id = 2; // ID камня
                map->grid[ey][ex] = 'R';
            }
            else if (r < 80) {
                ent.type = ENT_HEAL;
                ent.max_hp = 1;
                ent.hp = 1;
                ent.attack = 0; ent.defense = 0;
                ent.drop_item_id = 0;
                map->grid[ey][ex] = '+';
            }
            else {
                ent.type = ENT_MONSTER;
                ent.max_hp = 20 * scale;
                ent.hp = ent.max_hp;
                ent.attack = 3 * scale;
                ent.defense = 1 * scale;
                ent.drop_item_id = 0;
                map->grid[ey][ex] = 'M';
            }

            map->entities[map->entity_count] = ent;
            map->entity_count++;
        }
       

        char last_char = CELL_EMPTY;
        show_map(map);
        move_menu();

        bool end_sub_trip = false;
        while (!end_sub_trip) {
            char move_step;
            cout << "Ходите: ";
            cin >> move_step;

            if (cin.peek() != '\n' && cin.peek() != EOF) {
                cell_cleaning();
            }
            else {
                int next_x = player->x;
                int next_y = player->y;
                system("cls");
                if (move_step == 'A') next_x--;
                else if (move_step == 'W') next_y--;
                else if (move_step == 'S') next_y++;
                else if (move_step == 'D') next_x++;
                else if (move_step == 'Q' && last_char == CELL_EXIT) {
                    end_sub_trip = true;
                    in_trip = false;
                    printf("\nВы успешно покинули локацию! Пройдено этажей: %d\n", map->floor_count);
                }

                // Проверяем, не стена ли впереди
                if (!is_wall(map, next_y, next_x)) {
                    char target_cell = map->grid[next_y][next_x];

                    // Если впереди объект - ВЗАИМОДЕЙСТВУЕМ
                    if (target_cell == 'T' || target_cell == 'R' || target_cell == '+' || target_cell == 'M') {
                        for (int i = 0; i < map->entity_count; i++) {
                            if (map->entities[i].x == next_x && map->entities[i].y == next_y && map->entities[i].hp > 0) {
                                Entity* target = &map->entities[i];
                                if (target->type != ENT_HEAL) {
                                    player->stamina -= 2;
                                }

                                if (target->type == ENT_TREE || target->type == ENT_ROCK) {
                                    int dmg = player->attack - (target->defense / 2);
                                    if (dmg < 1) dmg = 1;
                                    target->hp -= dmg;

                                    printf("Вы ударили объект! (Осталось HP: %d)\n", (target->hp > 0 ? target->hp : 0));

                                    if (target->hp <= 0) {
                                        int empty_slot = -1;
                                        for (int s = 0; s < MAX_INVENTORY; s++) {
                                            if (player->inventory[s] == 0) {
                                                empty_slot = s;
                                                break;
                                            }
                                        }

                                        if (empty_slot != -1) {
                                            player->inventory[empty_slot] = target->drop_item_id;
                                            // Выводим текстовое название предмета
                                            printf("Вы разбили объект и получили: %s\n", player->index_item_array[target->drop_item_id]);
                                        }
                                        else {
                                            printf("Рюкзак полон! Ресурс пропал.\n");
                                        }
                                        map->grid[target->y][target->x] = CELL_EMPTY;
                                    }
                                }
                                // --- 2. АПТЕЧКИ / ЯГОДЫ (+) ---
                                else if (target->type == ENT_HEAL) {
                                    // Перемещаем игрока на клетку с кустом
                                    map->grid[player->y][player->x] = last_char;

                                    // Куст исчезает, поэтому запоминаем, что под ним была земля
                                    last_char = map->fragile_floor[next_y][next_x] ? CELL_FRAGILE : CELL_EMPTY;

                                    map->grid[next_y][next_x] = CELL_PLAYER;
                                    player->x = next_x;
                                    player->y = next_y;

                                    // Восстанавливаем здоровье и выносливость
                                    player->health += 20;
                                    if (player->health > player->max_health) player->health = player->max_health;

                                    player->stamina += 10;
                                    if (player->stamina > player->max_stamina) player->stamina = player->max_stamina;

                                    printf("Вы съели целебный куст! HP: %d, Выносливость: %d\n", player->health, player->stamina);

                                    target->hp = 0;
                                }
                                else if (target->type == ENT_MONSTER) {
                                    int dmg_to_monster = player->attack - (target->defense / 2);
                                    if (dmg_to_monster < 1) dmg_to_monster = 1;
                                    target->hp -= dmg_to_monster;

                                    // Урон монстра
                                    int dmg_to_player = target->attack - (player->defense / 2);
                                    if (dmg_to_player < 1) dmg_to_player = 1;
                                    player->health -= dmg_to_player;

                                    printf("Бой! Вы нанесли %d урона. Монстр нанес вам %d урона.\n", dmg_to_monster, dmg_to_player);

                                    if (target->hp <= 0) {
                                        printf("Монстр повержен! Вы получили 50 золота.\n");
                                        player->gold += 50;
                                        map->grid[target->y][target->x] = CELL_EMPTY;
                                    }

                                    if (player->health <= 0) {
                                        printf("Вы погибли в бою!\n");
                                        end_sub_trip = true;
                                        in_trip = false;
                                    }
                                }
                                break; // Выходим из цикла поиска
                            }
                        }
                    }
                    // Если впереди пустая клетка, дверь или выход - ДВИГАЕМСЯ
                    else {
                        map->grid[player->y][player->x] = last_char;
                        last_char = map->grid[next_y][next_x];
                        map->grid[next_y][next_x] = CELL_PLAYER;
                        player->x = next_x;
                        player->y = next_y;

                        // Трата выносливости (с бонусом Шахтера)
                        bool lose_stamina = true;
                        if (player->profession == miner && rand() % 100 < 50) lose_stamina = false;
                        if (lose_stamina) player->stamina--;
                    }
                }
            }

            // Защита от отрицательной выносливости
            if (player->stamina < 0) player->stamina = 0;

            // Логика хрупкого пола
            if (last_char == CELL_FRAGILE) {
                if (rand() % 101 < 51) cout << "Пол скрипит...\n";
                else {
                    is_fall = true;
                    end_sub_trip = true;
                    in_trip = true;
                    printf("Вы провалились! Этаж не засчитан.\n");
                }
            }
            if (last_char == CELL_EMPTY && map->fragile_floor[player->y][player->x]) {
                cout << "Осторожно, скрипучий пол!\n";
                last_char = CELL_FRAGILE;
            }

            // Логика перехода на новый этаж (через дверь)
            if (last_char == CELL_DOOR) {
                map->floor_count++;
                player->current_hour += 1;
                player->stamina -= 5;

                int reward = map->floor_reward * map->floor_count;
                if (player->profession == banker) {
                    reward *= 2;
                    printf("Бонус банкира: награда удвоена!\n");
                }
                player->gold += reward;

                is_fall = false;
                end_sub_trip = true;
                in_trip = true;
                printf("\nВы спустились на этаж %d! Получено золота: %d\n", map->floor_count, reward);
            }

            // Экстренная эвакуация
            if (player->stamina <= 0 || player->current_hour == 2) {
                player->gold /= 2;
                std::cout << "Экстренная эвакуация, вы теряете половину золота: " << player->gold << "\n";
                end_sub_trip = true;
                in_trip = false;
            }
            // Вывод статус-бара
            std::cout << "HP:" << player->health << "/" << player->max_health
                << "| Выносливость:" << player->stamina << "/" << player->max_stamina
                << "| Золото:" << player->gold
                << "| Этаж:" << map->floor_count
                << "| Время:" << player->current_hour << "\n";
            if (!end_sub_trip) show_map(map);
        }

        // ==========================================
        // ОСВОБОЖДЕНИЕ ПАМЯТИ ТЕКУЩЕГО ЭТАЖА
        // ==========================================
        for (int i = 0; i < map->height; ++i) {
            free(map->grid[i]);
            free(map->fragile_floor[i]);
        }
        free(map->grid);
        free(map->fragile_floor);
        free(map->entities); // Очищаем массив сущностей
    }

    // ОСВОБОЖДЕНИЕ САМОЙ СТРУКТУРЫ КАРТЫ
    printf("Память структуры карты по адресу %p освобождена\n", (void*)map);
    free(map);
}