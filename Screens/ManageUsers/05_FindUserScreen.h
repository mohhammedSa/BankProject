#include <iostream>
using namespace std;

class ClsFindUSerScreen : protected Screen
{
private:
    static void FindUser()
    {
        string username;
        username = ClsUser::ReadUsername();
        ClsUser User;
        if (ClsUser::isUserExists(username))
        {
            User = ClsUser::Find(username);
            User.PrintUserInfo();
        }
        else
        {
            cout << "\nUser does not exist.\n";
        }
    }

public:
    static void ShowFindUserScreen()
    {
        DrawScreenHeader("Find User Screen.");
        FindUser();
    }
};