
#ifndef COUNTER_1_7_2_MENU_H
#define COUNTER_1_7_2_MENU_H
#include "AllHeader.h"

class MenuManager {
    int currentState = 0;
    bool isRunning = true;
    const int menuSize = 4;
    string menuOptions[4] = {
            "Start Game", 
            "View Score History",
            "User Information",
            "Exit"};

    void hideCursor();

public:
    MenuManager();
    void run(unique_ptr<GameMap[]>& maps,unique_ptr<Gun[]>& guns,User &user);
    void handleSelection(unique_ptr<GameMap[]>& maps,unique_ptr<Gun[]>& guns,User &user);
};
string hashPassword(const string &password);
#endif //COUNTER_1_7_2_MENU_H
