#pragma once
#include <iostream>
#include "Person.h"
#include <vector>
#include <fstream>
using namespace std;

string ClientsFileName = "./Files/Clients_File.txt";

class ClsBankClient : public ClsPerson
{
private:
    enum enMode
    {
        EmptyMode = 0,
        updateMode = 1,
        addMode = 2
    };

    enMode _Mode;
    string _AccountNumber, _PinCode;
    double _Balance;

    static string Encrypred(string password, short key = 2)
    {
        // 65 -> 122
        string EncryptedPAssword;
        for (char C : password)
        {
            EncryptedPAssword += char((int)C + key);
        }
        return EncryptedPAssword;
    }
    static string Decrypred(string password, short key = 2)
    {
        string DecryptedPAssword;
        for (char C : password)
        {
            DecryptedPAssword += char((int)C - key);
        }
        return DecryptedPAssword;
    }

    static string _ConvertClientObjToLine(ClsBankClient Client, string delim = "#//#")
    {
        return Client.getFirstName() + delim +
               Client.getLastName() + delim +
               Client.getPhoneNumber() + delim +
               Client.getEmail() + delim +
               Client.GetAccountNumber() + delim +
               Encrypred(Client.GetPinCode()) + delim +
               to_string(Client.GetBalance());
    }

    static vector<string> _SplitLine(string line, string delim)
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

    static ClsBankClient _ConvertLineToClientObject(string line)
    {
        ClsBankClient Client;
        vector<string> vInfoLine = _SplitLine(line, "#//#");

        return ClsBankClient(enMode::updateMode, vInfoLine[0], vInfoLine[1], vInfoLine[2], vInfoLine[3], vInfoLine[4], Decrypred(vInfoLine[5]), stod(vInfoLine[6]));
    }

    static ClsBankClient _EmptyClientObject()
    {
        return ClsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0.0);
    }

    static void AddLineToFile(string FileName, string Line)
    {
        fstream ClientsFile;
        ClientsFile.open(FileName, ios::out | ios::app);

        if (ClientsFile.is_open())
        {
            ClientsFile << Line;
            ClientsFile << "\n";
            ClientsFile.close();
        }
    }

    static void ClearFile(string FileName)
    {
        fstream ClientsFile;
        ClientsFile.open(FileName, ios::out | ios::trunc);
        ClientsFile.close();
    }

    static void _SaveClientsDataToFile(vector<ClsBankClient> Clients)
    {
        ClearFile(ClientsFileName);

        for (int i = 0; i < Clients.size(); i++)
        {
            AddLineToFile(ClientsFileName, _ConvertClientObjToLine(Clients[i], "#//#"));
        }
    }

    void _Update()
    {
        vector<ClsBankClient> Clients = LoadClientsFromFile();

        for (ClsBankClient &C : Clients)
        {
            if (C.GetAccountNumber() == GetAccountNumber())
            {
                C = *this;
                break;
            }
        }
        _SaveClientsDataToFile(Clients);
    }

    void _AddClient()
    {
        AddLineToFile(ClientsFileName, _ConvertClientObjToLine(*this));
    }

public:
    ClsBankClient() {};

    ClsBankClient(enMode mode, string firstname, string lastname, string phoneNumber, string email,
                  string accountNumber, string pinCode, double balance)
        : ClsPerson(firstname, lastname, phoneNumber, email)
    {
        _Mode = mode;
        _AccountNumber = accountNumber;
        _PinCode = pinCode;
        _Balance = balance;
    }

    enum enSaveResult
    {
        svSucceeded = 1,
        svFailedEmptyObj = 2,
        svFailedAccountNumberExists = 3
    };

    bool isEmpty()
    {
        return _Mode == enMode::EmptyMode;
    }

    enSaveResult save()
    {
        switch (_Mode)
        {
        case enMode::EmptyMode:
            return enSaveResult::svFailedEmptyObj;
            break;

        case enMode::updateMode:
            _Update();
            return enSaveResult::svSucceeded;
            break;

        case enMode::addMode:
            if (ClsBankClient::isClientExists(_AccountNumber))
            {
                return enSaveResult::svFailedAccountNumberExists;
            }
            else
            {
                _AddClient();
                _Mode = updateMode;
                return enSaveResult::svSucceeded;
            }

        default:
            return enSaveResult::svFailedEmptyObj;
        }
    }

    void Deposit(short amount)
    {
        this->_Balance += amount;
        save();
    }

    bool Withdraw(short amount)
    {
        if (amount > _Balance)
        {
            return false;
        }
        else
        {
            this->_Balance -= amount;
            save();
            return true;
        }
    }

    bool DeleteClient()
    {
        vector<ClsBankClient> Clients = ClsBankClient::LoadClientsFromFile();
        ClearFile(ClientsFileName);

        fstream ClientsFile;
        ClientsFile.open(ClientsFileName, ios::out | ios::app);

        for (ClsBankClient &C : Clients)
        {
            if (this->_AccountNumber != C._AccountNumber)
            {
                if (ClientsFile.is_open())
                {
                    ClientsFile << _ConvertClientObjToLine(C, "#//#");
                    ClientsFile << "\n";
                }
            }
        }
        ClientsFile.close();

        *this = _EmptyClientObject();
        return true;
    }

    string GetAccountNumber()
    {
        return _AccountNumber;
    }

    void SetPinCode(string pincode)
    {
        _PinCode = pincode;
    }

    string GetPinCode()
    {
        return _PinCode;
    }

    void SetBalance(double balance)
    {
        _Balance = balance;
    }

    double GetBalance()
    {
        return _Balance;
    }

    static string ReadAccountNumber(string message)
    {
        cout << message;
        string accNumber;
        cin >> accNumber;
        return accNumber;
    }

    static void ReadClientInfo(string accountNumber, ClsBankClient &Client)
    {

        Client._AccountNumber = accountNumber;

        cout << "Enter First name: ";
        string firstname;
        cin >> firstname;
        Client.setFirstName(firstname);

        cout << "Enter Last name: ";
        string lastname;
        cin >> lastname;
        Client.setLastName(lastname);

        cout << "Enter Phone number: ";
        string phNumber;
        cin >> phNumber;
        Client.setPhoneNumber(phNumber);

        cout << "Enter Email: ";
        string email;
        cin >> email;
        Client.setEmail(email);

        cout << "Enter PinCode: ";
        string pinCode;
        cin >> pinCode;
        Client.SetPinCode(pinCode);

        cout << "Enter your balance: ";
        double Balance;
        cin >> Balance;
        Client.SetBalance(Balance);
    }

    static ClsBankClient ClientObjectForAdding(string accountNumber)
    {
        return ClsBankClient(enMode::addMode, "", "", "", "", accountNumber, "", 0.0);
    }

    static vector<string> LoadLinesFromFile()
    {
        vector<string> Lines;
        fstream MyFile;
        MyFile.open(ClientsFileName, ios::in);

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

    static vector<ClsBankClient> LoadClientsFromFile()
    {
        vector<ClsBankClient> Clients;
        vector<string> Lines = LoadLinesFromFile();
        for (string l : Lines)
        {
            Clients.push_back(_ConvertLineToClientObject(l));
        }
        return Clients;
    }

    static ClsBankClient Find(string accountNumber)
    {
        ClsBankClient Client;
        fstream MyFile;
        MyFile.open(ClientsFileName, ios::in);

        if (MyFile.is_open())
        {
            string line;
            while (getline(MyFile, line))
            {
                Client = _ConvertLineToClientObject(line);
                if (Client.GetAccountNumber() == accountNumber)
                {
                    MyFile.close();
                    return Client;
                }
            }
        }

        return _EmptyClientObject();
    }

    static ClsBankClient Find(string accountNumber, string pincode)
    {
        ClsBankClient Client;
        fstream MyFile;
        MyFile.open(ClientsFileName, ios::in);

        if (MyFile.is_open())
        {
            string line;
            while (getline(MyFile, line))
            {
                Client = _ConvertLineToClientObject(line);
                if (Client.GetAccountNumber() == accountNumber && Client.GetPinCode() == pincode)
                {
                    return Client;
                }
            }
            MyFile.close();
        }

        return _EmptyClientObject();
    }

    static bool isClientExists(string accNumber)
    {
        ClsBankClient Client = Find(accNumber);
        return !Client.isEmpty();
    }

    static double TotalBalances()
    {
        vector<ClsBankClient> Clients = LoadClientsFromFile();
        double TotalBalances = 0;

        for (short i = 0; i < Clients.size(); i++)
        {
            TotalBalances += Clients[i].GetBalance();
        }
        return TotalBalances;
    }
};