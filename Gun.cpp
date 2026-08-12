#include "Gun.h"

Gun::Gun() : ammoCount(20), price(1000), gunID("a12"), gunType(UNKNOWN), power(50)
{
    gunCount++;
}
Gun::Gun(int a, int p, string id, GunType t, int pow) // : ammoCount(a), price(p), gunID(id), gunType(t), power(pow)
{
    if (a < 0)
    {
        throw std::invalid_argument("ammo cannot be negative");
    }
    else
    {
        ammoCount = a;
        price = p;
        gunID = id;
        gunType = t;
        power = pow;
        gunCount++;
    }
}
Gun::Gun(const Gun &g) : ammoCount(g.ammoCount), price(g.price), gunID(g.gunID), gunType(g.gunType), power(g.power)
{
    gunCount++;
}
Gun::~Gun()
{
    gunCount--;
}
int Gun::getammo() const { return ammoCount; }
void Gun::setammo(int ammo) { ammoCount = ammo; }

int Gun::getprice() const { return price; }
void Gun::setprice(int p) { price = p; }

string Gun::getID() const { return gunID; }
void Gun::setID(string ID) { gunID = ID; }

GunType Gun::gettype() const { return gunType; }
void Gun::settype(GunType g) { gunType = g; }

int Gun::getpower() const { return power; }
void Gun::setpower(int pow) { power = pow; }

Gun &Gun::operator=(const Gun &other)
{
    if (this != &other)
    {
        ammoCount = other.ammoCount;
        price = other.price;
        gunID = other.gunID;
        gunType = other.gunType;
        power = other.power;
    }
    return *this;
}
bool Gun::operator==(const Gun &other) const
{
    return (gunID == other.gunID);
}
bool Gun::operator!=(const Gun &other) const
{
    return (gunID != other.gunID);
}
int Gun::gunCount = 0;

unique_ptr<Gun[]> createGuns()
{
    auto guns = make_unique<Gun[]>(4);

    // Initialize guns (using direct initialization)
    guns[0] = Gun(30, 2700, "AK47", GunType::AK47, 80);
    guns[1] = Gun(30, 3100, "M4A1", GunType::M4A1, 70);
    guns[2] = Gun(10, 4500, "AWP", GunType::AWP, 150);
    guns[3] = Gun(12, 300, "PISTOL", GunType::PISTOL, 30);

    return guns; // Ownership transferred to caller
}