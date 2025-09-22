#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

string CurrenciesFileName = "./Files/Currencies.txt";

class ClsCurrency
{
private:
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1
    };

    enMode _Mode;
    string _Code, _CountryName, _CurrencyName;
    float _Rate;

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

    static ClsCurrency EmptyCurrencyObject()
    {
        ClsCurrency EmptyCurrencyObject;
        EmptyCurrencyObject._Mode = EmptyMode;
        EmptyCurrencyObject._CountryName = "";
        EmptyCurrencyObject._Code = "";
        EmptyCurrencyObject._CurrencyName = "";
        EmptyCurrencyObject._Rate = 0.0;
        return EmptyCurrencyObject;
    }

    static ClsCurrency ConvertLineToCurrencyObject(string line)
    {
        vector<string> vStrings = _SplitLine(line);
        ClsCurrency CurrencyObject;
        CurrencyObject._Mode = UpdateMode;
        CurrencyObject._Code = vStrings[0];
        CurrencyObject._CountryName = vStrings[1];
        CurrencyObject._CurrencyName = vStrings[2];
        CurrencyObject._Rate = stof(vStrings[3]);

        return CurrencyObject;
    }

    static string ConvertCurrencyObjectToLine(ClsCurrency currency)
    {
        return currency._Code + "#//#" + currency._CountryName + "#//#" + currency._CurrencyName + "#//#" + to_string(currency._Rate);
    }

    static vector<ClsCurrency> _LoadCurrenciesList()
    {
        vector<ClsCurrency> Currencies;

        for (string l : LoadLinesFromFile())
        {
            Currencies.push_back(ConvertLineToCurrencyObject(l));
        }
        return Currencies;
    }

    static void _SaveDataToFile(vector<ClsCurrency> vCurrencies)
    {
        fstream CurrenciesFile;

        CurrenciesFile.open(CurrenciesFileName, ios::out);
        if (CurrenciesFile.is_open())
        {
            for (ClsCurrency &C : vCurrencies)
            {
                CurrenciesFile << ConvertCurrencyObjectToLine(C) << endl;
            }
            CurrenciesFile.close();
        }
    }

    void _Update()
    {
        vector<ClsCurrency> Currencies = _LoadCurrenciesList();
        for (ClsCurrency &C : Currencies)
        {
            if (C._Code == getCode())
            {
                C = *this;
                break;
            }
        }
        _SaveDataToFile(Currencies);
    }

    static string _UpperAllString(string str)
    {
        string upperStr = "";
        for (char c : str)
        {
            upperStr += toupper(c);
        }
        return upperStr;
    }

public:
    ClsCurrency() {};
    ClsCurrency(enMode mode, string countryName, string code, string currencyName, float rate)
    {
        _Mode = mode;
        _Code = code;
        _CurrencyName = currencyName;
        _CountryName = countryName;
        _Rate = rate;
    };

    bool isEmpty()
    {
        return _Mode == enMode::EmptyMode;
    }

    string getCode() { return _Code; }
    string getCountryName() { return _CountryName; }
    string getCurrencyName() { return _CurrencyName; }

    void updateRate(float newRate)
    {
        _Rate = newRate;
        _Update();
    }
    float getRate() { return _Rate; }

    static ClsCurrency FindByCode(string Code)
    {
        ClsCurrency currency;
        Code = _UpperAllString(Code);

        fstream CurrenciesFile;
        CurrenciesFile.open(CurrenciesFileName, ios::in);
        if (CurrenciesFile.is_open())
        {
            string line;
            while (getline(CurrenciesFile, line))
            {
                currency = ConvertLineToCurrencyObject(line);

                if (currency._Code == Code)
                {
                    CurrenciesFile.close();
                    return currency;
                }
            }
            CurrenciesFile.close();
        }
        return EmptyCurrencyObject();
    }

    static ClsCurrency FindByCountry(string Country)
    {
        ClsCurrency currency;
        Country = _UpperAllString(Country);

        fstream CurrenciesFile;
        CurrenciesFile.open(CurrenciesFileName, ios::in);
        if (CurrenciesFile.is_open())
        {
            string line;
            while (getline(CurrenciesFile, line))
            {
                currency = ConvertLineToCurrencyObject(line);

                if (_UpperAllString(currency._CountryName) == Country)
                {
                    CurrenciesFile.close();
                    return currency;
                }
            }
            CurrenciesFile.close();
        }
        return EmptyCurrencyObject();
    }

    bool isCurrencyExists(string Code)
    {
        return !FindByCode(Code).isEmpty();
    }

    static vector<ClsCurrency> GetCurrenciesList()
    {
        return _LoadCurrenciesList();
    }

    void PrintCurrencyInfo()
    {
        cout << "\nCurrency Card:\n";
        cout << "Cuurency code: " << getCode() << "\n";
        cout << "Cuurency Country name: " << getCountryName() << "\n";
        cout << "Cuurency name: " << getCurrencyName() << "\n";
        cout << "Cuurency Rate: " << getRate() << "\n";
    }
};