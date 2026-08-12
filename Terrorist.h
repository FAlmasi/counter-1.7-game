#ifndef TERRORIST_H
#define TERRORIST_H

#include "Player.h"

class Terrorist : public Player
{
private:
    bool hasBomb;
    bool plantedBomb;

public:
    Terrorist();
    Terrorist( string n, string idg, GunType gt, int h, int a, bool ial, bool iai, int m,IDguns&idgs,int ng, bool hb, bool pb);
    Terrorist( unique_ptr<Player> player,bool hb,bool pb);
    Terrorist(const Terrorist &t);
    ~Terrorist();

    bool gethasbomb() const;
    bool getplantedbomb() const;

    void sethasbomb(bool hb);
    void setplantedbomb(bool pb);
    Terrorist(Terrorist &&t) noexcept;
};

#endif //TERRORIST_H