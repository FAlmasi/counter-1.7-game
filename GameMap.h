#ifndef GAMEMAP_H
#define GAMEMAP_H

#include "AllHeader.h"

using namespace std;


class GameMap
{
private:
    string name;
    string designer;
    bool condition; // 1 for day & 0 for night

public:
    GameMap();
    GameMap(string n, string d, bool c);
    GameMap(GameMap &gm);
    ~GameMap();

    string getname() const;
    string getdesigner() const;
    bool getcondition() const;

    void setname(string n);
    void setdesigner(string d);
    void setcondition(bool c);
};
unique_ptr<GameMap[]> createGameMaps();

#endif //GAMEMAP_H