#pragma once
#include <iostream>
#include <vector>
#include "00_MainScreen.h"
#include "../Global.h"
using namespace std;

class ClsLoginScreen : protected Screen
{
private:
    static string DateAndTime()
    {
        time_t timeDate = time(0);
        tm *timedate = localtime(&timeDate);
        short Year = timedate->tm_year + 1900;
        short month = timedate->tm_mon + 1;
        short day = timedate->tm_mday;
        short hour = timedate->tm_hour;
        short minute = timedate->tm_min;
        string dateAndTime = to_string(day) + '/' + to_string(month) + '/' + to_string(Year) + '-' + to_string(hour) + ':' + to_string(minute);
        return dateAndTime;
    }

    static bool Login()
    {
        bool loginFailed = false;
        short counter = 0;
        string username;
        string password;

        do
        {
            if (loginFailed)
            {
                ++counter;
                cout << "\nInvalid Username/PAssword.\n";
                if (counter != 3)
                {
                    cout << "you have " << 3 - counter << "Trial(s).\n\n";
                }
            }

            if (counter == 3)
            {
                cout << "You are locked after 3 Trials.\n";
                return false;
            }

            username = ClsUser::ReadUsername();
            password = ClsUser::ReadPassword();

            CurrentUser = ClsUser::Find(username, password);

            loginFailed = CurrentUser.iUserEmpty();

        } while (loginFailed);

        CurrentUser.registerLogins(username, password, DateAndTime(), CurrentUser.getPermissions());
        ClsMainScreen::ShowMainMenu();
        return true;
    }

public:
    static bool ShowLoginScreen()
    {
        system("clear");
        DrawScreenHeader("Login Screen.");
        return Login();
    }
};