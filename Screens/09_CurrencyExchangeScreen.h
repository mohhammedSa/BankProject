#pragma once
#include <iostream>
#include "./Screen.h"
#include "./CurrencyExchange/01_CurrenciesListScreen.h"
#include "./CurrencyExchange/02_FindCurrencyScreen.h"
#include "./CurrencyExchange/03_UpdateCurrencyRateScreen.h"
#include "./CurrencyExchange/04_CurrencyCalculatorScreen.h"
using namespace std;

class ClsCurrencyExchangeScreen : Screen
{
private:
public:
    enum enCurrencyExchange
    {
        enCurrenciesList = 1,
        enFindCurrency = 2,
        enUpdateRate = 3,
        enCurrencyCalculator = 4,
        enMainMenu = 5
    };

    static void ReturnToCurrencyExchangeMenu()
    {
        cout << "Press any key to go back to currency exchange menu..." << flush;
        system("bash -c 'read'");
        CurrencyExchangeMenu();
    }

    static void ShowCurrenciesList()
    {
        ClsCurrenciesListScreen::ShowCurrenciesListScreen();
    }
    static void FindCurrency()
    {
        ClsFindCurrencyScreen::ShowFindCurrencyScreen();
    }
    static void UpdateCurrencyRate()
    {
        ClsUpdateCurrencyRateScreen::ShowUpdateRateScreen();
    }
    static void CurrencyCalculator()
    {
        ClsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
    }

    static void Logout() {}

    static enCurrencyExchange ReadOption()
    {
        cout << "Choose what do you want to do: [1 -> 5]: ";
        short option;
        cin >> option;
        return (enCurrencyExchange)option;
    }

    static void performCurrencyExchangeOption(enCurrencyExchange option)
    {
        switch (option)
        {
        case enCurrencyExchange::enCurrenciesList:
            system("clear");
            ShowCurrenciesList();
            ReturnToCurrencyExchangeMenu();
            break;

        case enCurrencyExchange::enFindCurrency:
            system("clear");
            FindCurrency();
            ReturnToCurrencyExchangeMenu();
            break;

        case enCurrencyExchange::enUpdateRate:
            system("clear");
            UpdateCurrencyRate();
            ReturnToCurrencyExchangeMenu();
            break;

        case enCurrencyExchange::enCurrencyCalculator:
            system("clear");
            CurrencyCalculator();
            ReturnToCurrencyExchangeMenu();
            break;

        default:
            Logout();
            break;
        }
    }

    static void CurrencyExchangeMenu()
    {
        system("clear");
        DrawScreenHeader("Currency Exchange screen.");
        cout << "=============================\n";
        cout << "Cuurnecy Ecxchange Menu.\n";
        cout << "=============================\n";
        cout << "[1] List currencies.\n";
        cout << "[2] Find currency.\n";
        cout << "[3] Update currency.\n";
        cout << "[4] Currency calculator.\n";
        cout << "[5] Main Menu.\n";
        cout << "=============================\n";
        performCurrencyExchangeOption(ReadOption());
    }

    static void ShowCurrencyExchangeScreen()
    {
        CurrencyExchangeMenu();
    }
};