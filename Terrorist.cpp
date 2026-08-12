#include "AllHeader.h"

Terrorist::Terrorist() : Player(), hasBomb(0), plantedBomb(0) {}
Terrorist::Terrorist( string n, string idg, GunType gt, int h, int a, bool ial, bool iai, int m,IDguns& idgs,int ng, bool hb, bool pb) : Player(n, idg, gt, h, a, ial, iai, m,idgs,ng), hasBomb(hb), plantedBomb(pb) {}
Terrorist::Terrorist( unique_ptr<Player> player,bool hb,bool pb)  :Player(move(*player)),hasBomb(hb), plantedBomb(pb) 
{
  if (!player) // اگر اشاره‌گر نال باشد
  {
    throw std::invalid_argument("Player pointer cannot be null"); 
  }
  // else
  // {
  //   hasBomb = hb;
  //   plantedBomb = pb;
  //   Player(move(*player));
  // }
}

Terrorist::Terrorist(const Terrorist &t)  // Added const
        : Player(t),
          hasBomb(t.hasBomb),
          plantedBomb(t.plantedBomb) {}

Terrorist::~Terrorist() {}

bool Terrorist::gethasbomb() const { return hasBomb; }
bool Terrorist::getplantedbomb() const { return plantedBomb; }

void Terrorist::sethasbomb(bool hb) { hasBomb = hb; }
void Terrorist::setplantedbomb(bool pb) { plantedBomb = pb; }

Terrorist::Terrorist(Terrorist &&t) noexcept
        : Player(std::move(t)),
          hasBomb(t.hasBomb),
          plantedBomb(t.plantedBomb) {}
