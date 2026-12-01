#pragma once


enum EntityType {
    ENT_TREE,
    ENT_ROCK,
    ENT_HEAL,
    ENT_MONSTER,
    ENT_NONE
};

struct Entity {
    EntityType type;
    int x, y; 
    int hp;            
    int max_hp;       
    int attack;        
    int defense;       
    int drop_item_id;  
    int crit_chance;
    int dodge_chance;
};