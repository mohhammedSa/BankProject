#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include "./Screens/Screen.h"
#include "/home/hamouda/01_Desk/Programming/ProjectsRepo/C++_Projects/OOP_Projects/BankProject/Screens/LoginScreen.h"
#include "./Logic/Client.h"
#include "./Logic/User.h"
#include "Global.h"
#include "./Screens/Transactions/04_TransferScreen.h"

using namespace std;

/* struct Currency
{
    string Country;
    string Code;
    string CurrencyName;
    float Rate;
};

static vector<string> _SplitLine(string line, string delim = "#//#")
{
    vector<string> Words;
    int pos = 0;
    string word;

    while ((pos = line.find(delim)) != delim.npos)
    {
        word = line.substr(0, pos);
        if (word != "")
        {
            Words.push_back(word);
        }
        line.erase(0, pos + delim.length());
    }
    if (line != "")
    {
        Words.push_back(line);
    }
    return Words;
}

static vector<string> LoadLinesFromFile()
{
    vector<string> Lines;
    fstream MyFile;
    MyFile.open(CurrenciesFileName, ios::in);

    if (MyFile.is_open())
    {
        string line;
        while (getline(MyFile, line))
        {
            Lines.push_back(line);
        }
        MyFile.close();
    }
    return Lines;
}

Currency ConvertLineToCurrencyObject(string line)
{
    vector<string> vStrings = _SplitLine(line);
    Currency CurrencyObject;
    CurrencyObject.Country = vStrings[0];
    CurrencyObject.Code = vStrings[1];
    CurrencyObject.CurrencyName = vStrings[2];
    CurrencyObject.Rate = stof(vStrings[3]);

    return CurrencyObject;
}

static vector<Currency> LoadCurrencies()
{
    vector<Currency> Currencies;

    for (string l : LoadLinesFromFile())
    {
        Currencies.push_back(ConvertLineToCurrencyObject(l));
    }
    return Currencies;
}

static Currency EmptyCurrencyObject()
{
    Currency EmptyCurrencyObject;
    EmptyCurrencyObject.Country = "";
    EmptyCurrencyObject.Code = "";
    EmptyCurrencyObject.CurrencyName = "";
    EmptyCurrencyObject.Rate = 0.0;
    return EmptyCurrencyObject;
}

static Currency FindCurrency(string code)
{
    Currency currency;

    fstream CurrenciesFile;
    CurrenciesFile.open(CurrenciesFileName, ios::in);
    if (CurrenciesFile.is_open())
    {
        string line;
        while (getline(CurrenciesFile, line))
        {
            currency = ConvertLineToCurrencyObject(line);

            if (currency.Code == code)
            {
                CurrenciesFile.close();
                return currency;
            }
        }
    }
    return EmptyCurrencyObject();
}

string UpperAllString(string str)
{
    string upperStr = "";
    for (char c : str)
    {
        upperStr += toupper(c);
    }
    return upperStr;
} */

int main()
{
     while (true)
    {
        if (!ClsLoginScreen::ShowLoginScreen())
        {
            break;
        }
    } 

    return 0;
}