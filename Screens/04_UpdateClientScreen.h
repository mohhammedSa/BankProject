#include <iostream>
using namespace std;

class ClsUpdateClientScreen : protected Screen
{
private:
    static string ReadAccountNumber(string message)
    {
        cout << message;
        string accNumber;
        cin >> accNumber;
        return accNumber;
    }
    static void ReadClientInfo(ClsBankClient &Client)
    {
        cout << "\nEnter First name: ";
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

    static void UpdateClient()
    {
        if (!CheckAccessRight(ClsUser::enUserPermissions::enUpdateClinet))
        {
            return;
        }
        string accNumber = ReadAccountNumber("Enter account number: ");

        while (!ClsBankClient::isClientExists(accNumber))
        {
            accNumber = ReadAccountNumber("\nAccount Number did not find. Enter another one: ");
        }
        ClsBankClient Client = ClsBankClient::Find(accNumber);
        Print(Client);

        cout << "\n\nUpdate Client info:\n";

        ReadClientInfo(Client);
        Print(Client);

        cout << "\nDo you want to peform this opearation [y/n]: ";
        char answer;
        cin >> answer;

        if (tolower(answer) == 'y')
        {
            ClsBankClient::enSaveResult result = Client.save();

            switch (result)
            {
            case ClsBankClient::enSaveResult::svFailedEmptyObj:
                cout << "Save failed empty object.\n";
                break;

            case ClsBankClient::enSaveResult::svSucceeded:
                cout << "Client info updated successfully\n";
                Print(Client);
                break;
            }
        }
    }

public:
    static void ShowUpdateClientScreen()
    {
        Screen::DrawScreenHeader("Update Client Screen.");
        UpdateClient();
    }
};