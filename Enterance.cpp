#include "AllHeader.h"

User::User(string _userName, string _nickNam, string _password, int _numberOfWins) : nickName(_nickNam), userName(_userName), password(_password), numberOfWins(_numberOfWins) {}
User::User(const User &user) : nickName(user.nickName), userName(user.userName), password(user.password), numberOfWins(user.numberOfWins) {}

string User::getUserName() const { return userName; }
string User::getNickName() const { return nickName; }
string User::getPassword() const { return password; }

Enterance::Enterance()
{
    cout << "WELCOME...\n";
    Sleep(2000);
}
Enterance::~Enterance() {}

void Enterance::enter(unique_ptr<GameMap[]> &maps, unique_ptr<Gun[]> &guns)
{
    system("cls");
    int n, flag = 0;
    while (1)
    {
        try
        {
            cout << "1.login\n2.sign up\n";
            cin >> n;
            if (n != 1 && n != 2)
            {
                ++flag;
                throw(n);
            }
            switch (n)
            {
            case 1:
                login(maps, guns);
                break;
            case 2:
                signup(maps, guns);
                break;
            default:
                throw(n);
                break;
            }
        }
        catch (int n)
        {
            if (flag < 3)
            {
                cerr << "wrong number:(\ntry again...\n";
                Sleep(20);
                system("cls");
            }
            else if (flag >= 3)
            {
                cerr << "Unfortunately, you have had 3 unsuccessful attempts...\n";
                Sleep(1000);
                system("cls");
                abort();
            }
        }
    }
}
void Enterance::signup(unique_ptr<GameMap[]> &maps, unique_ptr<Gun[]> &guns)
{
    string file = "data.txt";
    ifstream infile(file);

    if (!infile.is_open())
    {
        ofstream outfile(file);
        if (!outfile.is_open())
        {
            cout << "error\n";
            abort();
        }
        else
        {
            outfile.close();
        }

        infile.open(file);
    }
    string nickname, username, password;
    int numberOfWins;
    vector<User> users;
    system("cls");

    while (infile >> username >> nickname >> password >> numberOfWins)
    {
        users.push_back(User(username, nickname, password, numberOfWins));
    }
    while (1)
    {
        cout << "enter username\n";
        cin >> username;
        bool exists = any_of(users.begin(), users.end(), [&](const User &u)
                             { return u.getUserName() == username; });

        if (exists)
        {
            cout << "you can't use this" << endl;
        }
        else
        {
            break;
        }
    }
    cout << "enter nickname:\n";
    cin >> nickname;

    cout << "enter password:\n";
    cin >> password;
    password = hashPassword(password);

    cout << "signup was successfully!";
    User user(nickname, username, password, 0);
    ofstream outfile(file, ios::app);
    if (outfile.is_open())
    {
        outfile << username << " " << nickname << " " << password << " " << 0 << endl;
        outfile.close();
    }

    infile.close();

    MenuManager menu;
    menu.run(maps, guns,user);
}

void Enterance::login(unique_ptr<GameMap[]> &maps, unique_ptr<Gun[]> &guns)
{
    string file = "data.txt";
    ifstream infile(file);

    if (!infile.is_open())
    {
        ofstream outfile(file);
        if (!outfile.is_open())
        {
            cout << "error\n";
            abort();
        }
        outfile.close();
        infile.open(file);
    }

    string nickname, username, password;
    int numberOfWins;
    vector<User> users;
    system("cls");

    while (infile >> username >> nickname >> password >> numberOfWins)
    {
        users.push_back(User(username, nickname, password, numberOfWins));
    }

    while (true)
    {
        cout << "Enter username:\n";
        cin >> username;

        bool userFound = false;
        for (auto &user : users)
        {
            if (user.getUserName() == username)
            {
                userFound = true;

                while (true)
                {
                    cout << "Enter password:\n";
                    cin >> password;
                    password = hashPassword(password);

                    if (user.getPassword() == password)
                    {
                        MenuManager menu;
                        menu.run(maps, guns,user);
                        return; // برنامه رو تموم می‌کنیم یا از حلقه بیرون میایم
                    }

                    cout << "Wrong password, try again\n";

                    int choice;
                    while (true)
                    {
                        try
                        {
                            cout << "Enter 1 to try again\n"
                                 << "Enter 0 to sign up\n";
                            cin >> choice;

                            if (choice == 1)
                            {
                                break;
                            }
                            else if (choice == 0)
                            {
                                signup(maps, guns);
                                return;
                            }
                            else
                            {
                                throw choice;
                            }
                        }
                        catch (int)
                        {
                            cout << "Invalid choice. Try again.\n";
                        }
                    }
                }
            }
        }

        if (!userFound)
        {
            cout << "User not found.\n";
            int choice;
            while (true)
            {
                try
                {
                    cout << "Enter 1 to try again\n"
                         << "Don't have an account? Enter 0 to sign up\n";
                    cin >> choice;

                    if (choice == 1)
                    {
                        break;
                    }
                    else if (choice == 0)
                    {
                        signup(maps, guns);
                        return;
                    }
                    else
                    {
                        throw choice;
                    }
                }
                catch (int)
                {
                    cout << "Invalid input. Try again.\n";
                }
            }
        }
    }
}

string hashPassword(const string &password)
{
    hash<string> hasher;
    size_t hashed = hasher(password);
    return to_string(hashed);
}