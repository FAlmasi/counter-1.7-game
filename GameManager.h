#ifndef COUNTER_1_7_2_GAMEMANAGER_H
#define COUNTER_1_7_2_GAMEMANAGER_H
#include "AllHeader.h"
class GameManager
{
protected:
    vector<CT> ct;
    vector<Terrorist> terrorist;
    unique_ptr<GameMap> map; // تغییر به اشاره‌گر هوشمند
    bool result;
    static GameManager *instance;
    GameManager(std::vector<CT> &&c, std::vector<Terrorist> &&t, std::unique_ptr<GameMap> m);
    GameManager(const GameManager &) = delete;
    GameManager &operator=(const GameManager &) = delete;

public:
    static GameManager *getInstance(std::vector<CT> &&c, std::vector<Terrorist> &&t, std::unique_ptr<GameMap> m);
    ~GameManager(); // در heade
    static void destroyInstance(); // در header

    void startGame(unique_ptr<Gun[]> &guns);
    int calculatePlayerPower(Player &p, unique_ptr<Gun[]> &guns);
    void applyDamage(Player &player, int damage);
    vector<CT> getct();
};
#endif // COUNTER_1_7_2_GAMEMANAGER_H
