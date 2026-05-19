#include "Menus.h"

std::vector<Menus::Pokemon> Menus::loadStarters() {
    std::vector<Pokemon> starters;
    sqlite3* db;

    if (sqlite3_open("pokeDex.db", &db) != SQLITE_OK) {
        std::cerr << "Fejl ved åbning af database: " << sqlite3_errmsg(db) << "\n";
        return starters;
    }

    const char* sql = "SELECT id, name, Typing, BaseLVL, Rarity, HP, Attack, Defense "
                    "FROM Pokemon WHERE Rarity = 'Starter';";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            Pokemon p;
            p.id       = sqlite3_column_int(stmt, 0);
            p.pokename = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            p.typing   = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            p.baselvl  = sqlite3_column_int(stmt, 3);
            p.rarity   = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
            p.hp       = sqlite3_column_int(stmt, 5);
            p.attack   = sqlite3_column_int(stmt, 6);
            p.defense  = sqlite3_column_int(stmt, 7);
            starters.push_back(p);
        }
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return starters;
}

void Menus::displayMainMenu() {
    std::cout << "$$$$ Main Menu $$$$" << std::endl;
    std::cout << "1. Start New Game"   << std::endl;
    std::cout << "2. Load Game"        << std::endl;
    std::cout << "3. Exit"             << std::endl;
}

void Menus::characterCreator() {
    std::cout << "What is your character's name? ";
    std::cin >> name;
    std::cout << "\nWelcome " << name << "!\n" << std::endl;
    std::cout << "Choose your starter monster:\n" << std::endl;

    auto starters = loadStarters();

    if (starters.empty()) {
        std::cerr << "Ingen starters fundet!\n";
        return;
    }

    // Vis de 3 starters
    for (int i = 0; i < starters.size(); i++) {
        std::cout << (i + 1) << ". " << starters[i].pokename
                << "\n   Type: " << starters[i].typing
                << "\n   HP:   " << starters[i].hp
                << "\n   ATK:  " << starters[i].attack
                << "\n   DEF:  " << starters[i].defense
                << "\n" << std::endl;
    }


    
    std::cout << "Choose (1-" << starters.size() << "): ";
    int choice;
    std::cin >> choice;

    if (choice >= 1 && choice <= (int)starters.size()) {
        chosenStarter = starters[choice - 1];  // <- gemmer valget
        std::cout << "\nYou chose " << chosenStarter.pokename 
                << "! Good luck, " << name << "!\n";
    } else {
        std::cout << "Ugyldigt valg!\n";
    }
}

void Menus::debugmenu() {
    std::cout << "$$$$ Debug Menu $$$$"  << std::endl;
    std::cout << "1. Toggle God Mode"    << std::endl;
    std::cout << "2. Spawn Item"         << std::endl;
    std::cout << "3. Teleport"           << std::endl;
    std::cout << "4. Give best monsters" << std::endl;
    std::cout << "5. Back to Main Menu"  << std::endl;
}