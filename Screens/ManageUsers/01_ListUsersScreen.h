#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include "/home/hamouda/01_Desk/Programming/ProjectsRepo/C++_Projects/OOP_Projects/BankProject/Logic/User.h"
using namespace std;

class ClsListUsersScreen : protected Screen
{
public:
    static void ShowUsersList()
    {
        vector<ClsUser> Users = ClsUser::LoadUsersFromFile();
        cout << Users.size() << "\n";
        string subtitle = "(" + to_string(Users.size()) + ") User" + ((Users.size() > 1) ? "s." : ".");
        DrawScreenHeader("List Users Screen.", subtitle);

        cout << left << setw(15) << "Username"
             << setw(15) << "| Password"
             << setw(10) << "| Permissions\n";
        cout << "--------------------------------------------\n";
        for (ClsUser U : Users)
        {
            cout << left << setw(15) << U.getUsername()
                 << "| " << setw(13) << U.getPassword()
                 << "| " << setw(10) << U.getPermissions() << "\n";
        }
        cout << "--------------------------------------------\n";
    }
};