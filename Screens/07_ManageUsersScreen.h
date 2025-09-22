#include <iostream>
#include "./ManageUsers/02_AddNewUser.h"
#include "./ManageUsers/01_ListUsersScreen.h"
#include "./ManageUsers/03_DeleteUserScreen.h"
#include "./ManageUsers/04_UpdateUserScreeen.h"
#include "./ManageUsers/05_FindUserScreen.h"
using namespace std;

class ClsManageUsersScreen : protected Screen
{
private:
    enum enManageUser
    {
        enListUsers = 1,
        enAddUser = 2,
        enDeleteUser = 3,
        enUpdateUser = 4,
        enFindUser = 5,
        enLogout = 6
    };

    static enManageUser ReadUserMenuOption()
    {
        short choise;
        cout << "Choose what do you want to do: [1 to 6]: ";
        cin >> choise;

        while (choise < 1 || choise > 6)
        {
            cout << "\nNumber should be between 1 and 6.\n";
            cout << "Choose what do you want to do: [1 to 6]: ";
            cin >> choise;
        }
        return (enManageUser)choise;
    }

    static void ListUsers()
    {
        ClsListUsersScreen::ShowUsersList();
    }
    static void AddUsers()
    {
        AddNewUserScreen::ShowAddNewUserScreen();
    }
    static void DeleteUser()
    {
        ClsDeleteUsersScreen::ShowDeleteUserScreen();
    }
    static void UpdateUser()
    {
        ClsUpdateUserScreen::ShowUpdateUserScreen();
    }
    static void FindUser()
    {
        ClsFindUSerScreen::ShowFindUserScreen();
    }
    static void Logout() {}

    static void ReturnToManageUsersScreen()
    {
        cout << "Press any key to go back to manage users menu..." << flush;
        system("bash -c 'read'");
        ManageUsersMenu();
    }

    static void PerformUserMenuOption(enManageUser option)
    {
        system("clear");
        switch (option)
        {
        case enManageUser::enListUsers:
            ListUsers();
            ReturnToManageUsersScreen();
            break;
        case enManageUser::enAddUser:
            AddUsers();
            ReturnToManageUsersScreen();
            break;
        case enManageUser::enDeleteUser:
            DeleteUser();
            ReturnToManageUsersScreen();
            break;
        case enManageUser::enUpdateUser:
            UpdateUser();
            ReturnToManageUsersScreen();
            break;
        case enManageUser::enFindUser:
            FindUser();
            ReturnToManageUsersScreen();
            break;
        default:
            Logout();
            break;
        }
    }

    static void ManageUsersMenu()
    {
        system("clear");
        DrawScreenHeader("Manage Users Screen");
        cout << "\n=================================\n";
        cout << "\t Manage Users Menu\n";
        cout << "=================================\n";
        cout << "[1] List Users.\n";
        cout << "[2] Add New User.\n";
        cout << "[3] Delete User.\n";
        cout << "[4] Update User.\n";
        cout << "[5] Find User.\n";
        cout << "[6] Main Menu.\n";
        cout << "=================================\n";
        PerformUserMenuOption(ReadUserMenuOption());
    }

public:
    static void ShowManageUsersScreen()
    {
        if (!CheckAccessRight(ClsUser::enUserPermissions::enManageUSers))
        {
            return;
        }
        ManageUsersMenu();
    }
};