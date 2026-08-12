    #ifndef PLAYER_H
    #define PLAYER_H

    #include <string>
    #include <memory>  // smart pointers
    #include "Gun.h"  
    #include "RotatingLinkList.h" 
    #include "guid.h"
    
    class Player : public IDguns
    {
    private:
        string ID;
        string name;
        string IDgun;
        GunType guntype;
        int health;
        int armor;
        bool isalive;
        bool isAi;//1Ai 0human
        int money;
        IDguns idguns;//rotatinglink list
        
    

    public:
        int numberofguns;
        Player();
        Player(string n, string idg, GunType gt, int h, int a, bool ial, bool iai, int m,IDguns&idgs,int ng) ;
        Player(const Player &p);
        Player(Player&& p) noexcept;
        ~Player();

        string getID() const;
        string getname() const;
        string getIDgun() const ;
        GunType getguntype() const;
        int gethealth() const ;
        int getarmor() const;
        bool getisalive() const ;
        bool getisAi() const ;
        int getmoney() const ;
        

        void setID(string id) ;
        void setname(string n) ;
        void setIDgun(string ig) ;
        void setuntype(GunType gt) ;
        void sethealth(int h);
        void setarmor(int a) ;
        void setisalive(bool ial) ;
        void setisAi(bool iai) ;
        void setmoney(int m) ;
        void showguns();
        GunType Showgun(int i);
    };

    #endif // PLAYER_H
