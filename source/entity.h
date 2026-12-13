#pragma once

typedef enum {
    ENT_TREE,
    ENT_ROCK,
    ENT_HEAL,
    ENT_MONSTER,
    ENT_NONE
} EntityType;

typedef struct {
    EntityType type;
    int x, y;
    int hp;
    int max_hp;
    int attack;
    int defense;
    int drop_item_id;
} Entity;