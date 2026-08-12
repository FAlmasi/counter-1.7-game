#include "CT.h"

CT::CT() : Player(), hasKit(0), bombDisposal(0) {}
CT::CT(string n, string idg, GunType gt, int h, int a, bool ial, bool iai, int m, IDguns &idgs,int ng, bool hk, bool bd) : Player(n, idg, gt, h, a, ial, iai, m, idgs,ng), hasKit(hk), bombDisposal(bd) {}

CT::CT(unique_ptr<Player> player, bool hk, bool bd) : Player(move(*player)), hasKit(hk), bombDisposal(bd)
{
  if (!player) // اگر اشاره‌گر نال باشد
  {
    throw std::invalid_argument("Player pointer cannot be null"); 
  }
  // else
  // {
  //   hasKit = hk;
  //   bombDisposal = bd;
  //   Player(move(*player));
  // }
}

CT::CT(const CT &t) : Player(t), hasKit(t.hasKit), bombDisposal(t.bombDisposal) {}
CT::~CT() {}

CT::CT(CT &&other) noexcept
    : Player(std::move(other)),
      hasKit(other.hasKit),
      bombDisposal(other.bombDisposal) {}

bool CT::gethaskit() const { return hasKit; }
bool CT::getbombdisposal() const { return bombDisposal; }

void CT::sethaskit(bool hk) { hasKit = hk; }
void CT::setbombdisposal(bool bd) { bombDisposal = bd; }
