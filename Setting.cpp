#include "AllHeader.h"
#include <random>

#define rand 0

class State
{
public:
    int totalPrice;
    int gunCount;
    vector<int> Guns;

    State() : totalPrice(0), gunCount(0) {}
};

unique_ptr<Player> random(int money, unique_ptr<Gun[]> &guns, int r)
{
    bool isAi = (r != 1);

    string name;
    vector<string> names = {
        "Alice", "Bob", "Charlie", "David", "Emma",
        "Fiona", "George", "Hannah", "Isaac", "Julia",
        "Kevin", "Laura", "Mike", "Nina", "Oscar",
        "Paul", "Quincy", "Rachel", "Sam", "Tina"};

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> nameDist(0, names.size() - 1);

    int randomIndex = nameDist(gen);
    name = names[randomIndex];

    // Define the dp table
    vector<State> dp(money / 100 + 1);

    // Algorithm
    for (int m = 0; m <= money; m += 100) // m به واحد تومان کامل (100 تایی)
    {
        for (int i = 0; i < 4; ++i)
        {
            int price = guns[i].getprice();
            if (m >= price)
            {
                State candidate = dp[(m - price) / 100]; // Previous state
                candidate.totalPrice += price;
                candidate.gunCount += 1;
                candidate.Guns.push_back(i);

                if (candidate.totalPrice > dp[m / 100].totalPrice ||
                    (candidate.totalPrice == dp[m / 100].totalPrice && candidate.gunCount < dp[m / 100].gunCount))
                {
                    dp[m / 100] = candidate;
                }
            }
        }
    }

    IDguns idguns;
    int a = 0;
    Node::resetcount();

    for (auto t : dp[money / 100].Guns)
    {
        if (t < 0 || t >= 4)
        {
            cerr << "Error: Invalid gun index found." << endl;
            return nullptr;
        }
        idguns.addgun(guns[t].gettype());
    }

    if (dp[money / 100].Guns.empty())
    {
        cerr << "Error: No valid guns can be bought with money: " << money << endl;
        return nullptr;
    }

    uniform_int_distribution<> gunDist(0, dp[money / 100].Guns.size() - 1);
    randomIndex = gunDist(gen);
    string idgun = guns[dp[money / 100].Guns[randomIndex]].getID();
    GunType gun = guns[dp[money / 100].Guns[randomIndex]].gettype();
    // cout << Node::getcount() << endl;
    //  for(int i =1;i<=Node::getcount();i++){
    //  cout<<idguns.showgun(i);
    // }
    auto player = make_unique<Player>(name, idgun, gun, 1000, 500, 1, isAi, money, idguns,Node::getcount());
    // player->showguns();
    // cout << "...............................................\n";
    return player;
}
unique_ptr<Player> makeTestPlayer(string name, string idgun, GunType gun, int money, bool isAi)
{
    unique_ptr<Gun[]> testGuns(new Gun[4]{
        Gun(25, 500, "P1", GunType::PISTOL, 10),
        Gun(35, 300, "M4", GunType::M4A1, 12),
        Gun(90, 6000, "AWP", GunType::AWP, 5),
        Gun(45, 8000, "AK", GunType::AK47, 9),
    });
    vector<int> usedGuns = {0, 1, 2, 3}; // لیست سلاح‌های فرضی
    IDguns id;
    Node::resetcount();
    for (int t : usedGuns)
        id.addgun(testGuns[t].gettype());
    
    auto player= make_unique<Player>(name, idgun, gun, 1000, 500, true, isAi, money, id,4); // استفاده از move
    return player;
}

Setting::Setting() {}

void Setting::set(unique_ptr<GameMap[]> &maps, unique_ptr<Gun[]> &guns, User &user)
{

    cout << "Choose a map:\n1.Dust Horizon\n2.InfernoDistrict\n3.Blacksite9\n4.Overgrown Ruins\n5.NeonSiege\n";

    int t = 6, cn, tn;
    GameMap map;

    while (!(1 <= t && t <= 5))
    {
        try
        {
            cin >> t;
            if (!(1 <= t && t <= 5))
                throw string("Invalid choice ...\nPlease try again...");
            else
            {
                auto map = make_unique<GameMap>(maps[t - 1]);

                
                vector<CT> cts;
                vector<Terrorist> terrorists;
                if (rand)
                {
                    cout << "Enter the number of CTs:\n";
                    cin >> cn;

                    int min = floor(cn * 0.95);
                    int max = ceil(cn * 1.05);

                    cout << "Number of Terrorists must be between " << min << " and " << max << endl;
                    cout << "Enter the number of Terrorists:\n";
                    cin >> tn;

                    // exeption

                    bool valid = false;
                    while (!valid)
                    {
                        try
                        {
                            if (tn < min || tn > max)
                            {
                                throw string("Invalid number of Terrorists!\nPlease try again...");
                            }
                            else
                            {
                                valid = true;
                            }
                        }
                        catch (string &e)
                        {
                            cerr << e << endl;
                            cout << "Number of Terrorists must be between " << min << " and " << max << endl;
                            cout << "Enter the number of Terrorists:\n";
                            cin >> tn;
                        }
                    }
                    int r;
                    cout << "what team do you want to be?(1 ct or 2 terrorist)\n";
                    cin >> r;
                    int money;

                    random_device rd;
                    mt19937 gen(rd());
                    uniform_int_distribution<> pDist(0, 1);

                    int p1 = pDist(gen), p2 = pDist(gen), p3 = pDist(gen), p4 = pDist(gen);

                    for (int i = 0; i < cn; i++)
                    {
                        while (true)
                        {
                            cout << "Enter the money of CT " << i + 1 << ": ";
                            cin >> money;
                            auto player = random(money, guns, r);
                            if (player)
                            {
                                CT ct(move(player), p1, p2);
                                // ct.showguns();
                                cts.push_back(std::move(ct));
                                // cts[i].showguns();
                                // cts.emplace_back(std::move(player), p1, p2);
                                break;
                            }
                            else
                            {
                                cerr << "Invalid money amount. Try again.\n";
                            }
                        }
                    }

                    for (int i = 0; i < tn; i++)
                    {
                        while (true)
                        {
                            cout << "enter the money of Terrorist " << i + 1 << ":";
                            cin >> money;
                            auto player = random(money, guns, r);

                            if (player)
                            {
                                Terrorist terrorist(move(player), p1, p2);
                                terrorists.push_back(std::move(terrorist));
                                // terrorists.emplace_back(std::move(player), p1, p2);
                                break;
                            }
                            else
                            {
                                cerr << "Invalid money amount. Try again.\n";
                            }
                        }
                    }
                }
                else
                {

                    auto player1 = makeTestPlayer("Test_CT1", "P1", GunType::PISTOL, 3000, false);
                    CT ct1(move(player1), true, true);
                    cts.push_back(std::move(ct1));

                    auto player2 = makeTestPlayer("Test_CT2", "M4", GunType::M4A1, 3200, true);
                    CT ct2(move(player2), true, true);
                    cts.push_back(std::move(ct2));


                    auto player3 = makeTestPlayer("Test_T1", "AK", GunType::AK47, 3300, true);
                    Terrorist terrorist1(move(player3), true, false);
                    terrorists.push_back(std::move(terrorist1));

                    auto player4 = makeTestPlayer("Test_T2", "AWP", GunType::AWP, 4700, false);
                    Terrorist terrorist2(move(player4), true, false);
                    terrorists.push_back(std::move(terrorist2));

                    cout << "this is the test mode so you dont need to enter anything\n";
                }

                GameManager *game = GameManager::getInstance(std::move(cts), std::move(terrorists), std::move(map));
                game->startGame(guns);
                GameManager::destroyInstance();
                MenuManager menu;
                menu.run(maps, guns, user);
                bool ctAlive = false, tAlive = false;
                for (auto &ct : cts)
                    if (ct.getisalive())
                        ctAlive = true;
                for (auto &t : terrorists)
                    if (t.getisalive())
                        tAlive = true;

                assert(!(ctAlive && tAlive)); // نمی‌تونن هر دو زنده باشن

                //int ctPower = game->calculatePlayerPower(cts[0], testGuns);
                //int tPower = game->calculatePlayerPower(terrorists[0], testGuns);
                //assert(ctPower > 0 && tPower > 0);
            }
        }
        catch (string &e)
        {
            cerr << e << endl;
        }
    }
}
