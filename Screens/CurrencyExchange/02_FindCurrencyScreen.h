#pragma once
#include <iostream>
#include "/home/hamouda/01_Desk/Programming/ProjectsRepo/C++_Projects/OOP_Projects/BankProject/Logic/Currency.h"
using namespace std;

class ClsFindCurrencyScreen : Screen
{
private:
    static void _showResult(ClsCurrency Currency)
    {
        if (!Currency.isEmpty())
        {
            Currency.PrintCurrencyInfo();
        }
        else
        {
            cout << "Currency was not found.\n";
        }
    }
    static void FindCurrency()
    {
        ClsCurrency Currency;

        cout << "\nFind Currency by code or country name: [1/2]: ";
        short choose;
        cin >> choose;

        if (choose == 1)
        {
            string code;
            cout << "\nEnter currency Code you are looking for: ";
            cin >> code;
            Currency = ClsCurrency::FindByCode(code);
            _showResult(Currency);
        }
        else
        {
            string countryname;
            cout << "\nEnter currency country name you are looking for: ";
            cin >> countryname;
            Currency = ClsCurrency::FindByCountry(countryname);
            _showResult(Currency);
        }
    }

public:
    static void ShowFindCurrencyScreen()
    {
        DrawScreenHeader("Find Currency Screen.");
        FindCurrency();
    }
};
