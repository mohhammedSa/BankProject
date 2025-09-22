#pragma once
#include <iostream>
using namespace std;

class ClsCurrencyCalculatorScreen : Screen
{
private:
    static short ReadAmount()
    {
        short amount;
        cout << "\nEnter amount: ";
        cin >> amount;
        return amount;
    }
    static void _showFindCurrencyResult(ClsCurrency Cuurency)
    {
        if (!Cuurency.isEmpty())
        {
            Cuurency.PrintCurrencyInfo();
        }
        else
        {
            cout << "Currency does not found.\n";
        }
    }

    static float Calculation(ClsCurrency CurrencyFrom, ClsCurrency CurrencyTo, float amount)
    {
        float result = CurrencyTo.getRate() * amount / CurrencyFrom.getRate();
        return result;
    }

    static void ShowResult(ClsCurrency CurrencyFrom, ClsCurrency CurrencyTo, float amount, float result)
    {
        cout << "\n"
             << amount << " " << CurrencyFrom.getCode() << " = " << result << " " << CurrencyTo.getCode() << "\n";
    }

    static void CurrencyCalculaor()
    {
        ClsCurrency CurrencyFrom, CurrencyTo;

        string code;
        cout << "\nEnter currency Code you want to calculat from: ";
        cin >> code;
        CurrencyFrom = ClsCurrency::FindByCode(code);

        cout << "\nEnter currency Code you want to calculat to: ";
        cin >> code;
        CurrencyTo = ClsCurrency::FindByCode(code);

        _showFindCurrencyResult(CurrencyFrom);
        _showFindCurrencyResult(CurrencyTo);

        short amount = ReadAmount();
        float calculationResult = Calculation(CurrencyFrom, CurrencyTo, amount);

        ShowResult(CurrencyFrom, CurrencyTo, amount, calculationResult);
    }

public:
    static void ShowCurrencyCalculatorScreen()
    {
        DrawScreenHeader("Currency Calculatorscreen.");
        CurrencyCalculaor();
    }
};