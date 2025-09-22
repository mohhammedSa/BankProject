#include <iostream>
using namespace std;

class ClsUpdateUserScreen : protected Screen
{
private:
    static void UpdateUSer()
    {
        string username = ClsUser::ReadUsername();

        while (!ClsUser::isUserExists(username))
        {
            cout << "User does not exist.\n";
            username = ClsUser::ReadUsername();
        }

        ClsUser User = ClsUser::Find(username);
        User.PrintUserInfo();

        cout << "Do you want to update this user? [y/n]: ";
        char answer;
        cin >> answer;

        if (tolower(answer) == 'y')
        {
            ClsUser::ReadUpdatedUserInfo(username, User);
            User.PrintUserInfo();
            User.Save();
            cout << "\nUser updated successfully\n";
        }
        else
        {
            cout << "\nUser did not updated.\n";
        }
    };

public:
    static void ShowUpdateUserScreen()
    {
        DrawScreenHeader("Update User Screen.");
        UpdateUSer();
    };
};