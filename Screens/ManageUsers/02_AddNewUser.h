// #include <iostream>
#include <iostream>
#include "/home/hamouda/01_Desk/Programming/ProjectsRepo/C++_Projects/OOP_Projects/BankProject/Logic/User.h"
using namespace std;

class AddNewUserScreen : protected Screen
{

    static void AddNewUser()
    {
        string username = ClsUser::ReadUsername();

        while (ClsUser::isUserExists(username))
        {
            cout << "'" << username << "'" << " is already exists.\n\n";
            username = ClsUser::ReadUsername();
        }

        ClsUser User = ClsUser::_EpmtyUserObjectForAdd(username);
        ClsUser::ReadUserInfo(username, User);

        cout << "\nDo you want to add this user? [y/n]: ";
        char answer;
        cin >> answer;

        if (tolower(answer) == 'y')
        {
            User.Save();
            cout << "\nClient Added Successfully\n";
            User.PrintUserInfo();
        }
        else
        {
            cout << "\nOperation Failed.\n";
        }
    }

public:
    static void ShowAddNewUserScreen()
    {
        DrawScreenHeader("Add new user screen.");
        AddNewUser();
    }
};