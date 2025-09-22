#pragma once
#include <iostream>
#include "../Logic/User.h"
#include "../Global.h"
#include <ctime>
using namespace std;

class Screen
{
protected:
    static void DateAndTime()
    {
        time_t timeDate = time(0);
        tm *timedate = localtime(&timeDate);
        short Year = timedate->tm_year + 1900;
        short month = timedate->tm_mon + 1;
        short day = timedate->tm_mday;

        cout << "Date: " << day << "/" << month << "/" << Year << "\n\n";
    }
    static void DrawScreenHeader(string title, string subtitle = "", bool HasAccessRight = true)
    {
        cout << "----------------------------------------------------------------------------------------------------------------\n";
        cout << "\t\t\t\t\t" << title << "\n";
        if (subtitle != "")
        {
            cout << "\t\t\t\t\t   " << subtitle << "\n";
        }
        cout << "----------------------------------------------------------------------------------------------------------------\n";
        if (HasAccessRight)
        {
            cout << "User: " << CurrentUser.getUsername() << "\n";
            DateAndTime();
        }
    }

    static bool CheckAccessRight(ClsUser::enUserPermissions Permission)
    {
        if (!CurrentUser.isHasPermission(Permission))
        {
            DrawScreenHeader("Access Denied, Contact your admin", "", false);
            return false;
        }
        else
            return true;
    }
};
