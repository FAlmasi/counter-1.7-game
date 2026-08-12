
#ifndef COUNTER_1_7_2_LOGIN_SIGNUP_H
#define COUNTER_1_7_2_LOGIN_SIGNUP_H
#include "AllHeader.h"
#include "GameMap.h"
#include "Gun.h"
class GameMap;
class Gun;


class User
{
protected:
    string userName;
    string nickName;
    string password;
    int numberOfWins;

public:
    User(string _userName, string _nickNam, string _password, int _numberOfWins);
    User(const User &user);
    string getUserName() const;
    string getNickName() const;
    string getPassword() const;
};

class Enterance
{
public:
    Enterance();
    ~Enterance();
    void enter(unique_ptr<GameMap[]>& maps,unique_ptr<Gun[]>& guns);
    void login(unique_ptr<GameMap[]>& maps,unique_ptr<Gun[]>& guns);
    void signup(unique_ptr<GameMap[]>& maps,unique_ptr<Gun[]>& guns);
};

string hashPassword(const string &password);

#endif //COUNTER_1_7_2_LOGIN_SIGNUP_H
