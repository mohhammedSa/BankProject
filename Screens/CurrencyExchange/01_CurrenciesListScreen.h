#pragma once
#include <iostream>
#include "/home/hamouda/01_Desk/Programming/ProjectsRepo/C++_Projects/OOP_Projects/BankProject/Logic/Currency.h"
#include <iomanip>
using namespace std;

class ClsCurrenciesListScreen : Screen
{
private:
    static void CurrenciesList()
    {
        vector<ClsCurrency> vCurrencies = ClsCurrency::GetCurrenciesList();
        string subtitle = "(" + to_string(vCurrencies.size()) + ") Currency.";
        DrawScreenHeader("Currencies List Screen.", subtitle);
        cout << "---------------------------------------------------------------------------------------------\n";
        cout << "| " << left << setw(8) << "Code"
             << setw(30) << "| Countryname"
             << setw(42) << "| Name"
             << setw(10) << "| Rate/(1$)\n";
        cout << "---------------------------------------------------------------------------------------------\n";

        if (vCurrencies.size() == 0)
        {
            cout << "Do currencies available in the system.\n";
        }
        else
            for (ClsCurrency &C : vCurrencies)
            {
                cout << "| " << left << setw(8) << C.getCode()
                     << "| " << setw(28) << C.getCountryName()
                     << "| " << setw(40) << C.getCurrencyName()
                     << "| " << setw(9) << C.getRate() << "\n";
            }
        cout << "---------------------------------------------------------------------------------------------\n";
    }

public:
    static void ShowCurrenciesListScreen()
    {

        CurrenciesList();
    }
};
