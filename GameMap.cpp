#include "GameMap.h"

GameMap::GameMap() : name("field"), designer("alex"), condition(0) {}
GameMap::GameMap(string n, string d, bool c) : name(n), designer(d), condition(c) {}
GameMap::GameMap(GameMap &gm) : name(gm.name), designer(gm.designer), condition(gm.condition) {}
GameMap::~GameMap() {}

string GameMap::getname() const { return name; }
string GameMap::getdesigner() const { return designer; }
bool GameMap::getcondition() const { return condition; }

void GameMap::setname(string n) { name = n; }
void GameMap::setdesigner(string d) { designer = d; }
void GameMap::setcondition(bool c) { condition = c; }

unique_ptr<GameMap[]> createGameMaps() {
    auto maps = std::make_unique<GameMap[]>(5); // Allocates memory for 5 GameMaps

    // Initialize the maps
    maps[0] = GameMap("DustHorizon", "nili", 1);
    maps[1] = GameMap("InfernoDistrict", "hana", 0);
    maps[2] = GameMap("Blacksite9", "hani", 0);
    maps[3] = GameMap("OvergrownRuins", "almasi", 1);
    maps[4] = GameMap("NeonSiege", "rozhan", 1);

    return maps; // Ownership transferred to the caller
}


//int main() {
//    auto maps = createGameMaps(); // Automatically manages memory
//
//    // Access the maps (just like a raw array)
//    std::cout << "First map: " << maps[0].getName() << std::endl;
//    std::cout << "Second map: " << maps[1].getName() << std::endl;
//
//    // No need to delete! Memory is freed automatically when `maps` goes out of scope.
//    return 0;
//}
