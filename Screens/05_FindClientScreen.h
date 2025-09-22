#include <iostream>
using namespace std;

class ClsFindClientScreen : protected Screen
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
        cout << "First name    : " << Client.getFirstName() << "\n";
        cout << "Last name     : " << Client.getLastName() << "\n";
        cout << "FullName      : " << Client.FullName() << "\n";
        cout << "Email         : " << Client.getEmail() << "\n";
        cout << "Phone number  : " << Client.getPhoneNumber() << "\n";
        cout << "Acc Number    : " << Client.GetAccountNumber() << "\n";
        cout << "PinCode       : " << Client.GetPinCode() << "\n";
        cout << "Balance       : " << Client.GetBalance() << "\n";
        cout << "---------------------------\n";
    }

    static void FindClient()
    {
        if (!CheckAccessRight(ClsUser::enUserPermissions::enFindClient))
        {
            return;
        }
        string accNumber = ReadAccountNumber("Enter account number to search for: ");
        ClsBankClient Client = ClsBankClient::Find(accNumber);
        if (!Client.isEmpty())
        {
            cout << "\nClient found.\n";
            Print(Client);
        }
        else
        {
            cout << "Client did not found.\n";
        }
    }

public:
    static void ShowFindClientScreen()
    {
        Screen::DrawScreenHeader("Find Client Screen.");
        FindClient();
    }
};