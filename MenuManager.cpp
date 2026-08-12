#include "AllHeader.h"

MenuManager::MenuManager() {}

void MenuManager::hideCursor()
{
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(consoleHandle, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &cursorInfo);
}

void MenuManager::run(unique_ptr<GameMap[]>& maps,unique_ptr<Gun[]>& guns,User &user)
{
    hideCursor();

    while (isRunning)
    {
        system("cls");

        for (int i = 0; i < menuSize; ++i)
        {
            if (i == currentState)
            {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10);
                cout << "> " << menuOptions[i] << endl;
            }
            else
            {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
                cout << "  " << menuOptions[i] << endl;
            }
        }

        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);

        int input = _getch();
        switch (input)
        {
            case 72:{
                currentState = (currentState - 1 + menuSize) % menuSize;
                break;
            }
            case 80:{
                currentState = (currentState + 1) % menuSize;
                break;
            }
            case 13:{
                handleSelection(maps,guns,user);
                break;
            }
            case 27:{
                isRunning = false;
                break;
            }
            default:
                break;
        }
    }
}
void MenuManager::handleSelection(unique_ptr<GameMap[]>& maps,unique_ptr<Gun[]>& guns,User &user)
{
    system("cls");
    switch (currentState)
    {
        case 0:{
            cout << "Opening game settings..." << endl;
            Sleep(2000);
            system("cls");
            Setting s;
            s.set(maps, guns,user);
            break;
        }
        case 1:{
            cout << "Showing score history..." << endl;
            break;
        }
        case 2:{
            cout << "Displaying user information..." << endl;
            Sleep(1000);
            system("cls");
            cout<<"Nick Name:"<<user.getNickName()<<"\nUser Name:"<<user.getUserName();
            Sleep(2000);
            system("cls");
            run(maps, guns,user);
            break;
        }
        case 3:{
            cout << "Exiting program." << endl;
            Sleep(1000);
            isRunning = false;
            abort();
            return;
        }
    }
    cout << "\nPress any key to return to the menu...";
    _getch();
}