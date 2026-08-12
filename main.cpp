/************************************************** MAIN ******************************************************************/

// #include "AllHeader.h"

// int main()
// {
//     auto maps = createGameMaps();
//     auto guns = createGuns();
//     Enterance start;
//     start.enter(maps, guns);
//     return 0;
// }

/**************************************************CT Test******************************************************************/

// #include <iostream>
// #include <cassert>
// #include <memory>
// #include "AllHeader.h"

// using namespace std;

// void test_basic_ct_creation()
// {
//     IDguns dummyGuns;
//     CT ct("Arash", "gun5", AK47, 100, 40, true, false, 1800, dummyGuns,4, true, false);
//     assert(ct.gethaskit() == true);
//     assert(ct.getbombdisposal() == false);
//     cout << "test_basic_ct_creation passed\n";
// }

// void test_edge_case_disarm_without_kit()
// {
//     IDguns dummyGuns;
//     CT ct("Kaveh", "gun6", PISTOL, 90, 30, true, false, 1000, dummyGuns,4, false, true);
//     assert(!ct.gethaskit());
//     assert(ct.getbombdisposal()); // باید بررسی بشه آیا منطقیه یا نه
//     cout << "test_edge_case_disarm_without_kit passed\n";
// }

// void test_invalid_null_ptr()
// {
//     try
//     {
//         std::unique_ptr<Player> nullPlayer = nullptr;
//         CT ct(std::move(nullPlayer), false, false); // Use std::move
//         assert(false);
//     }
//     catch (const std::invalid_argument &e)
//     {
//         cout << "error: " << e.what() << endl;
//     }
//     catch (...)
//     {
//         cout << "test_invalid_null_ptr passed (caught unknown exception)" << endl;
//     }
// }

// int main()
// {
//     test_basic_ct_creation();
//     test_edge_case_disarm_without_kit();
//     test_invalid_null_ptr();
//     return 0;
// }

/****************************************************Game Map Test****************************************************************/

// #include <iostream>
// #include <cassert>
// #include <memory>
// #include "AllHeader.h"

// using namespace std;

// void test_default_constructor()
// {
//     GameMap gm;
//     assert(gm.getname() == "field");
//     assert(gm.getdesigner() == "alex");
//     assert(gm.getcondition() == 0);
//     cout << "test_default_constructor passed\n";
// }

// void test_custom_constructor()
// {
//     GameMap gm("Dust2", "Ali", 1);
//     assert(gm.getname() == "Dust2");
//     assert(gm.getdesigner() == "Ali");
//     assert(gm.getcondition() == 1);
//     cout << "test_custom_constructor passed\n";
// }

// void test_create_game_maps_function()
// {
//     // Solution 1: Keep as unique_ptr (recommended)
//     unique_ptr<GameMap[]> maps = createGameMaps();
//     assert(maps != nullptr);
//     assert(maps[0].getname() == "DustHorizon");
//     assert(maps[1].getdesigner() == "hana");
//     assert(maps[2].getcondition() == 0);
//     assert(maps[4].getname() == "NeonSiege");

//     // Solution 2: If you really need shared_ptr
//     // shared_ptr<GameMap> maps(createGameMaps().release());
//     // assert(maps.get()[0].getname() == "DustHorizon");

//     cout << "test_create_game_maps_function passed\n";
// }

// int main()
// {
//     test_default_constructor();
//     test_custom_constructor();
//     test_create_game_maps_function();
//     return 0;
// }

/****************************************************Gun Test****************************************************************/

// #include <iostream>
// #include <cassert>
// #include "AllHeader.h"

// using namespace std;

// void test_basic_gun_creation()
// {
//     Gun g(30, 1500, "g1", AK47, 80);
//     assert(g.getammo() == 30);
//     assert(g.getprice() == 1500);
//     assert(g.getID() == "g1");
//     assert(g.gettype() == AK47);
//     assert(g.getpower() == 80);
//     cout << "test_basic_gun_creation passed\n";
// }

// void test_edge_case_zero_ammo()
// {
//     Gun g(0, 100, "g2", PISTOL, 10);
//     assert(g.getammo() == 0);
//     assert(g.getpower() == 10);
//     cout << "test_edge_case_zero_ammo passed\n";
// }

// void test_invalid_negative_ammo()
// {
//     try
//     {
//         Gun g(-10, 500, "g3", M4A1, 70); // خطا: تیر منفی
//         assert(false);                   // نباید به این خط برسیم
//     }
//     catch (const std::invalid_argument &e)
//     {
//         cout << "error: " << e.what() << endl;
//     }
//     catch (...)
//     {
//         cout << "test_invalid_negative_ammo passed (caught exception)\n";
//     }
// }

// int main()
// {
//     test_basic_gun_creation();
//     test_edge_case_zero_ammo();
//     test_invalid_negative_ammo();
//     return 0;
// }

/****************************************************Player Test****************************************************************/

#include <iostream>
#include <cassert>
#include "AllHeader.h"

using namespace std;

void test_basic_player_creation()
{
    IDguns dummyGuns;
    Player p("John", "gun1", AK47, 100, 50, true, false, 2000, dummyGuns, 4);
    assert(p.getname() == "John");
    assert(p.getIDgun() == "gun1");
    assert(p.getguntype() == AK47);
    assert(p.gethealth() == 100);
    assert(p.getarmor() == 50);
    assert(p.getmoney() == 2000);
    cout << "test_basic_player_creation passed\n";
}

void test_edge_case_zero_health()
{
    IDguns dummyGuns;
    Player p("Jane", "gun2", AWP, 0, 20, false, true, 500, dummyGuns, 4);
    assert(p.gethealth() == 0);
    // isalive فیلدی جداست، پس مقداردهی دستی اهمیت دارد
    cout << "test_edge_case_zero_health passed\n";
}

void test_invalid_negative_money()
{
    try
    {
        IDguns dummyGuns;
        Player p("Error", "gun3", PISTOL, 50, 10, true, false, -100, dummyGuns, 4);
        assert(false); // نباید ساخته بشه
    }
    catch (const std::invalid_argument &e)
    {
        cout << "error: " << e.what() << endl;
    }
    catch (...)
    {
        cout << "test_invalid_negative_money passed (caught exception)\n";
    }
}

int main()
{
    test_basic_player_creation();
    test_edge_case_zero_health();
    test_invalid_negative_money();
    return 0;
}

/****************************************************Terrorist Test****************************************************************/

#include <iostream>
#include <cassert>
#include <memory>
#include "AllHeader.h"

using namespace std;

void test_basic_terrorist_creation()
{
    IDguns dummyGuns;
    Terrorist t("Ali", "gun1", AK47, 100, 50, true, false, 1500, dummyGuns, 4, true, false);
    assert(t.gethasbomb() == true);
    assert(t.getplantedbomb() == false);
    cout << "test_basic_terrorist_creation passed\n";
}

void test_edge_case_bomb_not_planted_yet()
{
    IDguns dummyGuns;
    Terrorist t("Omar", "gun2", PISTOL, 90, 30, true, true, 800, dummyGuns, 4, true, false);
    assert(t.gethasbomb());
    assert(!t.getplantedbomb());
    cout << "test_edge_case_bomb_not_planted_yet passed\n";
}

void test_invalid_null_player_ptr()
{
    try
    {
        unique_ptr<Player> nullPlayer = nullptr;
        Terrorist t(move(nullPlayer), false, false); // خطر: اشاره‌گر خالی
        assert(false);
        //  نباید به اینجا برسیم
    }
    catch (const std::invalid_argument &e)
    {
        cout << "error: " << e.what() << endl;
    }
    catch (...)
    {
        cout << "test_invalid_null_player_ptr passed (caught exception)\n";
    }
}

int main()
{
    test_basic_terrorist_creation();
    test_edge_case_bomb_not_planted_yet();
    test_invalid_null_player_ptr();
    return 0;
}
