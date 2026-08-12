#ifndef GUN_H
#define GUN_H

#include <memory> // برای استفاده از std::shared_ptr
#include <iostream>

using namespace std;

enum GunType
{
    UNKNOWN,
    AK47,
    M4A1,
    AWP,
    PISTOL
};

class Gun
{
private:
    int ammoCount;
    int price;
    string gunID;
    GunType gunType;
    int power;
    static int gunCount;

public:
    Gun();
    Gun(int a, int p, string id, GunType t, int pow);
    Gun(const Gun &g);
    ~Gun();
    int getammo() const;
    void setammo(int ammo);

    int getprice() const;
    void setprice(int p);

    string getID() const;
    void setID(string ID);

    GunType gettype() const;
    void settype(GunType g);

    int getpower() const;
    void setpower(int pow);

    Gun &operator=(const Gun &other);
    bool operator==(const Gun &other) const;
    bool operator!=(const Gun &other) const;
};
unique_ptr<Gun[]> createGuns();
#endif // GUN_H