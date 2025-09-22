#include <iostream>
using namespace std;

class ClsDeleteUsersScreen : protected Screen
{
private:
    static bool DeleteUser()
    {
        string username = ClsUser::ReadUsername();

        if (ClsUser::isUserExists(username))
        {
            ClsUser User = ClsUser::Find(username);
            User.PrintUserInfo();

            cout << "Do you wnat to delete '" << username << "' [y/n] ? ";
            char answer;
            cin >> answer;
            if (tolower(answer) == 'y')
            {
                User.DeleteUser();
                cout << "User delete successfully./n";
            }
            else
            {
                cout << "Deleted failed.\n";
            }
            return true;
        }
        else
        {
            cout << "User did not exist.\n";
            return false;
        }
    }

public:
    static void ShowDeleteUserScreen()
    {
        DrawScreenHeader("Delete User Screen.");
        DeleteUser();
    }
};