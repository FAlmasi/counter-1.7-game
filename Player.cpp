#include "Player.h"

Player::Player() : IDguns()
{
    GuidV7 guidGenerator;          // ایجاد یک نمونه از GuidV7
    ID = guidGenerator.generate(); // تولید ID منحصر به فرد

    // مقداردهی سایر فیلدها
    name = "abc";
    IDgun = "a23";
    guntype = UNKNOWN;
    health = 5;
    armor = 1;
    isalive = true;
    isAi = false;
    money = 1000;
}

Player::Player(string n, string idg, GunType gt, int h, int a, bool ial, bool iai, int m, IDguns &idgs,int ng)  : name(n), IDgun(idg), guntype(gt), health(h), armor(a), isalive(ial), isAi(iai), money(m), idguns(idgs),numberofguns(ng)
{
    if (m < 0)
    {
        throw std::invalid_argument("money cannot be negative");
    }
    else if (a < 0)
    {
        throw std::invalid_argument("armor cannot be negative");
    }
    //     name = n;
    //     IDgun = idg;
    //     guntype = gt;
    //     health = h;
    //     armor = a;
    //     isalive = ial;
    //     isAi = iai;
    //     money = m;
    //     idguns = idgs;
        GuidV7 guidGenerator; // ایجاد یک نمونه از GuidV7
        ID = guidGenerator.generate();
    
}
Player::Player(const Player &p) : ID(p.ID), name(p.name), IDgun(p.IDgun), guntype(p.guntype), health(p.health), armor(p.armor), isalive(p.isalive), isAi(p.isAi), money(p.money) {}
Player::Player(Player &&p) noexcept
    : idguns(std::move(p.idguns)),
      ID(p.ID),
      name(std::move(p.name)),
      IDgun(p.IDgun),
      guntype(std::move(p.guntype)),
      health(p.health),
      armor(p.armor),
      isalive(p.isalive),
      isAi(p.isAi),
      money(p.money),
      numberofguns(p.numberofguns)
{
}

Player::~Player() {}

string Player::getID() const { return ID; }
string Player::getname() const { return name; }
string Player::getIDgun() const { return IDgun; }
GunType Player::getguntype() const { return guntype; }
int Player::gethealth() const { return health; }
int Player::getarmor() const { return armor; }
bool Player::getisalive() const { return isalive; }
bool Player::getisAi() const { return isAi; }
int Player::getmoney() const { return money; }

void Player::setID(string id) { ID = id; }
void Player::setname(string n) { name = n; }
void Player::setIDgun(string ig) { IDgun = ig; }
void Player::setuntype(GunType gt) { guntype = gt; }
void Player::sethealth(int h) { health = h; }
void Player::setarmor(int a) { armor = a; }
void Player::setisalive(bool ial) { isalive = ial; }
void Player::setisAi(bool iai) { isAi = iai; }
void Player::setmoney(int m) { money = m; }
void Player::showguns()
{
    for (int i = 1; i <= Node::getcount(); i++)
    {
        cout << idguns.showgun(i) << endl;
    }
}
GunType Player::Showgun(int i)
{
    return idguns.showgun(i);
}