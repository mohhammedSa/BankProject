#include <iostream>
using namespace std;

class ClsDepositScreen : protected Screen
{

private:
    static string ReadAccountNumber(string message)
    {
        cout << message;
        string accNumber;
        cin >> accNumber;
        return accNumber;
    }

    static void Print(ClsBankClient Client)
    {
        cout << "\nClient's info: \n";
        cout << "---------------------------\n";
        cout << "FullName      : " << Client.FullName() << "\n";
        cout << "Account Number    : " << Client.GetAccountNumber() << "\n";
        cout << "Balance       : " << Client.GetBalance() << "\n";
        cout << "---------------------------\n";
    }

    static void Deposit()
    {
        string accNumber = ReadAccountNumber("Enter account number: ");
        while (!ClsBankClient::isClientExists(accNumber))
        {
            cout << "Client does not exist.";
            accNumber = ReadAccountNumber("Enter account number: ");
        }
        ClsBankClient Client = ClsBankClient::Find(accNumber);
        Print(Client);

        short amount;
        cout << "\nEnter amount you want to deposit:";
        cin >> amount;

        char answer;
        cout << "\nDo you want to perform this transaction: [y/n]: ";
        cin >> answer;

        if (tolower(answer) == 'y')
        {
            Client.Deposit(amount);
            cout << "\nBalance updated successfully.\n";
            cout << "New Balance is: " << Client.GetBalance() << "\n\n";
        }
        else
        {
            cout << "Operation Failed.\n";
        }
    }

public:
    static void ShowDepositScreen()
    {
        DrawScreenHeader("Deposit Screen.");
        Deposit();
    }
};
