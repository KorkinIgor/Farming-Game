#pragma once
#include <stdbool.h>
#include <time.h>

#define MAX_INVENTORY 10
#define MAX_NAME_LENGTH 33
#define MAX_ITEMS_COUNT 10
#define MAX_ITEM_NAME 64
#define HOURS_IN_DAY 24
#define MAX_ACHIEVEMENTS 10 

typedef enum { miner = 0, scout = 1, banker = 2 } Profession;

typedef struct {
    int total_steps;
    int trees_cut;
    int rocks_mined;
    int heals_collected;
    int monsters_killed;
    int max_depth;
    int max_damage_dealt;
    int max_damage_taken;
    double min_floor_time;
    double total_time_played;
} Stats;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Profession profession;
    int current_day;
    int current_hour;

    int health;
    int max_health;
    int stamina;
    int max_stamina;
    int gold;

    int attack;
    int defense;

    int x;
    int y;

    int inventory[MAX_INVENTORY];
    char index_item_array[MAX_ITEMS_COUNT][MAX_ITEM_NAME];

    Stats stats;
    bool achievements[MAX_ACHIEVEMENTS];
} Player;

void init_player(Player* player);
void create_or_reset_player(Player** player_ptr);
void choose_profession(Player* player);
const char* get_profession_name(Profession prof);
void record_file(Player* player);
void input_player_name(Player* player);
void write_diary(Player* player);
void search_item(Player* player);
void work(Player* player);
void show_inventory(Player* player);
void change_item(Player* player);
void clear_cell(Player* player);
void search_unique_items(Player* player);
void show_character_card(Player* player);
void time_management(Player* player);
void show_stats(Player* player);
void save_game(Player* player);
bool load_game(Player** player_ptr, const char* filename);
void check_achievements(Player* player, char* message); // <-- ДОБАВЛЕН ПАРАМЕТР