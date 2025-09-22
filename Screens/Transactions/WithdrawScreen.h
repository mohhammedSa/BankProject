#include <iostream>
using namespace std;

class ClsWithdrawScreen : protected Screen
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

    static void Withdraw()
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
        cout << "Enter amount you want to withdraw:";
        cin >> amount;

        char answer;
        cout << "Do you want to perform this operation: [y/n]: ";
        cin >> answer;

        if (tolower(answer) == 'y')
        {
            if (Client.Withdraw(amount))
            {
                cout << "\nBalance updated successfully.\n";
                cout << "New Balance is: " << Client.GetBalance() << "\n\n";
            }
            else
            {
                cout << "Amount exceed balance.\n";
            }
        }
        else
        {
            cout << "Operation Failed.\n";
        }
    }

public:
    static void ShowWithdrawScreen()
    {
        DrawScreenHeader("Withdraw Screen.");
        Withdraw();
    }
};
