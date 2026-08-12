#include "AllHeader.h"
#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define BLUE "\033[34m"
#define YELLOW "\033[33m"

GameManager::GameManager(std::vector<CT>&& c, std::vector<Terrorist>&& t, std::unique_ptr<GameMap> m)
    : map(std::move(m)), result(false), ct(std::move(c)), terrorist(std::move(t)) {}


GameManager* GameManager::instance = nullptr;

GameManager* GameManager::getInstance(std::vector<CT>&& c, std::vector<Terrorist>&& t, std::unique_ptr<GameMap> m) {
    if (instance == nullptr) {
        instance = new GameManager(std::move(c), std::move(t), std::move(m));
    }
    return instance;
}

void GameManager::startGame( unique_ptr<Gun[]> &guns)
{
    
    int tIndex = 0;
    int ctIndex = 0;
    
    int flag=1;
    while (flag)
    {
        while (tIndex < terrorist.size() && ctIndex < ct.size())
        {
            Terrorist &tPlayer = terrorist[tIndex];
            CT &ctPlayer = ct[ctIndex];

            if (!tPlayer.getisalive())
            {
                tIndex++;
                continue;
            }
            if (!ctPlayer.getisalive())
            {
                ctIndex++;
                continue;
            }

            int tPower = calculatePlayerPower(tPlayer,guns);
            int ctPower = calculatePlayerPower(ctPlayer,guns);

            if (tPower > ctPower)
            {
                int damage = tPower - ctPower;
                applyDamage(ctPlayer, damage);

                cout << RED << "Terrorist " << tPlayer.getname() << RESET << " damaged " << BLUE << "CT " << ctPlayer.getname() << RESET << " for " << damage << " points." << endl;

                if (!ctPlayer.getisalive())
                {
                    cout << BLUE << "CT " << ctPlayer.getname() << RESET << " has been " << RED << "DEFEATED!" << RESET << endl;
                }

                if (!ctPlayer.getisalive())
                    ctIndex++;
            }
            else if (ctPower > tPower)
            {
                int damage = ctPower - tPower;
                applyDamage(tPlayer, damage);

                cout << BLUE << "CT " << ctPlayer.getname() << RESET << " damaged " << RED << "Terrorist " << tPlayer.getname() << RESET << " for " << damage << " points." << endl;

                if (!tPlayer.getisalive())
                {
                    cout << RED << "Terrorist " << tPlayer.getname() << RESET << " has been " << BLUE << "DEFEATED!" << RESET << endl;
                }

                if (!tPlayer.getisalive())
                    tIndex++;
            }
            else
            {
                int damage = tPower;
                applyDamage(tPlayer, damage);
                applyDamage(ctPlayer, damage);

                cout << RED << "Terrorist " << tPlayer.getname() << RESET << " and " << BLUE << "CT " << ctPlayer.getname() << RESET << " both got equal hits! Damage: " << damage << endl;

                if (!tPlayer.getisalive())
                {
                    cout << RED << "Terrorist " << tPlayer.getname() << RESET << " has been " << BLUE << "DEFEATED!" << RESET << endl;
                }
                if (!ctPlayer.getisalive())
                {
                    cout << BLUE << "CT " << ctPlayer.getname() << RESET << " has been " << RED << "DEFEATED!" << RESET << endl;
                }

                tIndex++;
                ctIndex++;
            }

            

            bool tAlive = false;
            for (const auto &p : terrorist)
                if (p.getisalive())
                {
                    tAlive = true;
                    break;
                }

            bool ctAlive = false;
            for (const auto &p : ct)
                if (p.getisalive())
                {
                    ctAlive = true;
                    break;
                }

            if (!tAlive && !ctAlive)
            {
                cout << YELLOW << "The game ended in a draw!" << RESET << endl;
                break;
            }
            else if (!tAlive)
            {
                cout << BLUE << "CT team won!" << RESET << endl;
                Sleep(3000);
                result=1;
                flag=0;
                break;
            }
            else if (!ctAlive)
            {
                cout << RED << "Terrorist team won!" << RESET << endl;
                Sleep(3000);
                result=0;
                flag=0;
                break;
                
            }
            Sleep(500);
        }

        tIndex = 0;
        ctIndex = 0;
    }
}

int GameManager::calculatePlayerPower(Player &p,unique_ptr<Gun[]> &guns)
{
    int power = p.getmoney();


    for (int i=1;i<=p.numberofguns;i++)
    {
        for(int j=0;j<4;j++){
            if(guns[j].gettype()==p.Showgun(i)){
                power+=guns[j].getammo()*guns[j].getpower();
                break;
            }
        }
        
    }

    return power;
}

void GameManager::applyDamage(Player &player, int damage)
{
    int armor = player.getarmor();
    if (armor >= damage)
    {
        player.setarmor(armor - damage);
    }
    else
    {
        int remaining = damage - armor;
        player.setarmor(0);
        player.sethealth(player.gethealth() - remaining);
    }

    if (player.gethealth() <= 0)
    {
        player.setisalive(false);
        player.sethealth(0);
    }
}
vector<CT> GameManager::getct(){
    return ct;
}
GameManager::~GameManager() {
    instance = nullptr;
}

void GameManager::destroyInstance() {
    delete instance;
    instance = nullptr;
}

