#pragma once
#include <iostream>
#include <iomanip>
#include "../Logic/User.h"
#include "Screen.h"
using namespace std;

class ClsLoginRegisterScreen : protected Screen
{
private:
    static void PrintLoginRegister(ClsUser::LoginRegister LoginRegister)
    {

        cout << "| " << left << setw(20) << LoginRegister.enTime
             << "| " << left << setw(15) << LoginRegister.enUsername
             << "| " << left << setw(15) << LoginRegister.enPassword
             << "| " << left << setw(15) << LoginRegister.enPermissions << "\n";
        cout << "----------------------------------------------------------------------\n";
    }
    static void PrintLoginRegisterList()
    {
        if (!CheckAccessRight(ClsUser::enUserPermissions::enShowLoginRegister))
        {
            return;
        }

        vector<ClsUser::LoginRegister> LoginsRegister = ClsUser::LoadLoginsRegister();
        string subtitle = to_string(LoginsRegister.size()) + " Record(s).";
        DrawScreenHeader("Login Register List Screen.", subtitle);
        cout << "----------------------------------------------------------------------\n";
        cout << "| " << left << setw(20) << "Date & Time"
             << "| " << left << setw(15) << "Username"
             << "| " << left << setw(15) << "Password"
             << "| " << left << setw(15) << "Permissions";
        cout << "\n----------------------------------------------------------------------\n";

        for (ClsUser::LoginRegister LoginRegister : LoginsRegister)
        {
            PrintLoginRegister(LoginRegister);
        }
    }

public:
    static void ShowLoginRegisterScreen()
    {
        PrintLoginRegisterList();
    }
};