#pragma once
#include <iostream>
#include "/home/hamouda/01_Desk/Programming/ProjectsRepo/C++_Projects/OOP_Projects/BankProject/Logic/Client.h"

class ClsTransferScreen : protected Screen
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

    static void PrintInfo(ClsBankClient Client)
    {
        cout << "\nClient Info:\n";
        cout << "Firstame: " << Client.getFirstName() << "\n";
        cout << "Account number: " << Client.GetAccountNumber() << "\n";
        cout << "Balance: " << Client.GetBalance() << "\n\n";
    }

    static ClsBankClient CheckClientExistance(string message)
    {
        ClsBankClient Client;
        string accountNumber = ClsBankClient::ReadAccountNumber(message);
        while (!ClsBankClient::isClientExists(accountNumber))
        {
            cout << "\nClient does not exists.\n";
            accountNumber = ClsBankClient::ReadAccountNumber(message);
        }
        Client = ClsBankClient::Find(accountNumber);
        PrintInfo(Client);
        return Client;
    }
    static void Transfer()
    {
        ClsBankClient ClientFrom, ClientTo;
        ClientFrom = CheckClientExistance("Enter account number to transfer from: ");
        ClientTo = CheckClientExistance("Enter account number to transfer To: ");

        short amount;
        cout << "Enter amount to Transfer: ";
        cin >> amount;

        while (amount > ClientFrom.GetBalance())
        {
            cout << "\nAmount exceeds client balance.\n";
            cout << "Enter amount to Transfer: ";
            cin >> amount;
        }

        char answer;
        cout << "\nAre you sure want to perform this operation: [y/n]: ";
        cin >> answer;

        if (tolower(answer) == 'y')
        {
            ClientFrom.Withdraw(amount);
            ClientTo.Deposit(amount);

            cout << "\nTransfer done successfully\n";

            PrintInfo(ClientFrom);
            PrintInfo(ClientTo);

            CurrentUser.registerTransfer(DateAndTime(),
                                         ClientFrom.GetAccountNumber(),
                                         ClientTo.GetAccountNumber(),
                                         amount,
                                         ClientFrom.GetBalance(),
                                         ClientTo.GetBalance(),
                                         CurrentUser.getUsername());
        }
        else
        {
            cout << "\nTransfer Failed.\n";
        }
    }

public:
    static void showTransferScreen()
    {
        DrawScreenHeader("Transfer Screen.\n");
        Transfer();
    }
};