#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "sqlite3.h"

class Menus {
public:
    struct Pokemon {
        int id;
        std::string pokename;
        std::string typing;
        int baselvl;
        std::string rarity;
        int hp;
        int attack;
        int defense;
    };

    std::string name;
    Pokemon chosenStarter;

    std::vector<Pokemon> loadStarters();
    void displayMainMenu();
    void characterCreator();
    void debugmenu();
};