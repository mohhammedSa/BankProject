#include <iostream>
using namespace std;

class ClsDeleteClientScreen : protected Screen
{
private:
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

    static string ReadAccountNumber(string message)
    {
        cout << message;
        string accNumber;
        cin >> accNumber;
        return accNumber;
    }
    static void DeleteClient()
    {

        if (!CheckAccessRight(ClsUser::enUserPermissions::enDeleteClient))
        {
            return;
        }
        string accNumber = ReadAccountNumber("Enter account number to delete: ");
        while (!ClsBankClient::isClientExists(accNumber))
        {
            cout << "Client with account number " << accNumber << " does not exist\n";
            accNumber = ReadAccountNumber("Enter account number to delete: ");
        }

        ClsBankClient Client = ClsBankClient::Find(accNumber);
        Print(Client);

        cout << "\nDo you want to confirm his operation [y/n]: ";
        char answer;
        cin >> answer;

        if (answer == tolower('y'))
        {
            if (Client.DeleteClient())
            {
                cout << "Client deleted successfully.\n";
                Print(Client);
            }
            else
            {
                cout << "Client was not deleted.\n";
                
            }
        }
        else
        {
            cout << "Operation Failed\n";
        }
    }

public:
    static void ShowDeleteClientScreen()
    {
        Screen::DrawScreenHeader("Delete Client Screen.");
        DeleteClient();
    }
};