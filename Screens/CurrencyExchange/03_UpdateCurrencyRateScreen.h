#pragma once
#include <iostream>
using namespace std;

class ClsUpdateCurrencyRateScreen : Screen
{
private:
    static void UpdateCurrencyRate()
    {
        ClsCurrency Currency;

        string code;
        cout << "\nEnter currency Code you are looking for: ";
        cin >> code;
        Currency = ClsCurrency::FindByCode(code);

        if (!Currency.isEmpty())
        {
            Currency.PrintCurrencyInfo();
        }
        else
        {
            cout << "Currency does not found.\n";
        }

        cout << "\nEnter new currency rate: ";
        float newRate;
        cin >> newRate;

        Currency.updateRate(newRate);
        cout << "\n Currency Rate updated successfully \n";
        Currency.PrintCurrencyInfo();
    }

public:
    static void
    ShowUpdateRateScreen()
    {
        DrawScreenHeader("Update Currency rate screen.");
        UpdateCurrencyRate();
    }
};
