#include <iostream>
#include <vector>
#include <algorithm>   
#include "Menus.h"

int main() {
    Menus menus;
    int choice;

    menus.displayMainMenu();
    std::cin >> choice;

    if (choice == 1) {
        menus.characterCreator();
        // Efter valg kan du tilgå den valgte starter sådan:
        // menus.chosenStarter.pokename osv.
    }

    return 0;
}