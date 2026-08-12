#ifndef CT_H
#define CT_H

#include "Player.h"

class CT : public Player
{
private:
    bool hasKit;
    bool bombDisposal;

public:
    CT();
    CT( string n, string idg, GunType gt, int h, int a, bool ial, bool iai, int m,IDguns& ids,int ng, bool hk, bool bd);
    CT(unique_ptr<Player> player, bool hk, bool bd);
    CT(const CT &t) ;
    ~CT();
    CT(CT &&other) noexcept;
    bool gethaskit() const;
    bool getbombdisposal() const;

    void sethaskit(bool hk) ;
    void setbombdisposal(bool bd);
};

#endif //CT_H