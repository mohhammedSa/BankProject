#include <iostream>
#include "01_ClientsListScreen.h"
#include "02_AddClientScreen.h"
#include "03_DeleteClientScreen.h"
#include "04_UpdateClientScreen.h"
#include "05_FindClientScreen.h"
#include "06_TransactionsScreen.h"
#include "07_ManageUsersScreen.h"
#include "08_LoginRegisterScreen.h"
#include "09_CurrencyExchangeScreen.h"
#include "../Global.h"
using namespace std;

class ClsMainScreen : protected Screen
{
private:
    enum enMainMenuOptions
    {
        eClientsList = 1,
        eAddClient = 2,
        eDeleteClient = 3,
        eUpdateClient = 4,
        eFindClient = 5,
        eTransactions = 6,
        eManageUsers = 7,
        enLoginsRegister = 8,
        enCurrencyExchange = 9,
        eLogout = 10
    };
    static void ShowClientsList()
    {
        ClsClientsListScreen::ShowClientsList();
    }
    static void AddNewClient()
    {
        ClsAddClientScreen::ShowAddClientScreen();
    }
    static void DeleteClient()
    {
        ClsDeleteClientScreen::ShowDeleteClientScreen();
    }
    static void UpdateClient()
    {
        ClsUpdateClientScreen::ShowUpdateClientScreen();
    }
    static void FindClient()
    {
        ClsFindClientScreen::ShowFindClientScreen();
    }
    static void Transactions()
    {
        ClsTransactionsScreen::ShowTransactionsScreen();
    }
    static void ManageUsers()
    {
        ClsManageUsersScreen::ShowManageUsersScreen();
    }
    static void ShowLoginsRegister()
    {
        ClsLoginRegisterScreen::ShowLoginRegisterScreen();
    }
    static void CurrencyExchange()
    {
        ClsCurrencyExchangeScreen::ShowCurrencyExchangeScreen();
    }
    static void Logout()
    {
        CurrentUser = ClsUser::Find("", "");
    }
    static void ReturnToMainMenu()
    {
        cout << "Press any key to go back to main menu..." << flush;
        system("bash -c 'read'");
        ShowMainMenu();
    }

    static enMainMenuOptions ReadMainMenuOption()
    {
        short answer;
        cout << "Choose what do you want to do? [1 to 10]: ";
        cin >> answer;
        while (answer < 1 || answer > 10)
        {
            cout << "Enter a number between 1 and 10.\n";
            cout << "Choose what do you want to do? [1 to 10]: ";
            cin >> answer;
        }
        return (enMainMenuOptions)answer;
    }

    static void PerformMainMenuOption(enMainMenuOptions option)
    {
        switch (option)
        {
        case enMainMenuOptions::eClientsList:
            system("clear");
            ShowClientsList();
            ReturnToMainMenu();
            break;
        case enMainMenuOptions::eAddClient:
            system("clear");
            AddNewClient();
            ReturnToMainMenu();
            break;
        case enMainMenuOptions::eUpdateClient:
            system("clear");
            UpdateClient();
            ReturnToMainMenu();
            break;
        case enMainMenuOptions::eDeleteClient:
            system("clear");
            DeleteClient();
            ReturnToMainMenu();
            break;
        case enMainMenuOptions::eFindClient:
            system("clear");
            FindClient();
            ReturnToMainMenu();
            break;
        case enMainMenuOptions::eTransactions:
            system("clear");
            Transactions();
            ShowMainMenu();
            break;
        case enMainMenuOptions::eManageUsers:
            system("clear");
            ManageUsers();
            ShowMainMenu();
            break;
        case enMainMenuOptions::enLoginsRegister:
            system("clear");
            ShowLoginsRegister();
            ReturnToMainMenu();
            break;
        case enMainMenuOptions::enCurrencyExchange:
            system("clear");
            CurrencyExchange();
            ShowMainMenu();
            break;
        default:
            Logout();
            break;
        }
    }

    static void MainMenuOptions()
    {
        cout << "==========================================\n";
        cout << "\t\tMain Menu\n";
        cout << "==========================================\n";
        cout << "\t[1] Show Clients List.\n";
        cout << "\t[2] Add new Client.\n";
        cout << "\t[3] Delete Client.\n";
        cout << "\t[4] Update Client.\n";
        cout << "\t[5] Find Client.\n";
        cout << "\t[6] Transactions.\n";
        cout << "\t[7] Manage Users.\n";
        cout << "\t[8] Login Register.\n";
        cout << "\t[9] Currency exchange.\n";
        cout << "\t[10] Logout.\n";
        cout << "==========================================\n";
        PerformMainMenuOption(ReadMainMenuOption());
    }

public:
    static void ShowMainMenu()
    {
        system("clear");
        DrawScreenHeader("Main Screen");
        MainMenuOptions();
    }
};
