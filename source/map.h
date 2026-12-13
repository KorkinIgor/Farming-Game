#pragma once
#include <stdbool.h>
#include "player.h"
#include "entity.h"

#define MAP_MIN_SIZE 5
#define MAP_MAX_SIZE 30

typedef enum {
    CELL_EMPTY = '.',
    CELL_WALL = '#',
    CELL_PLAYER = '@',
    CELL_DOOR = 'D',
    CELL_EXIT = 'U',
    CELL_FRAGILE = ','
} CellType;

typedef struct {
    char** grid;
    bool** fragile_floor;
    int width;
    int height;
    int floor_count;
    int floor_reward;
    Entity* entities;
    int entity_count;
} Map;

void move_menu(void);
void show_map(const Map* map);
bool is_wall(const Map* map, int pos_y, int pos_x);
void trip_character(Player* player);