#include <iostream>
// #include "Screen.h"
// #include "./Logic/Client.h"
#include "../Logic/User.h"
using namespace std;

class ClsAddClientScreen : protected Screen
{
private:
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
    static void AddClient()
    {
        if (!CheckAccessRight(ClsUser::enUserPermissions::enAddClient))
        {
            return;
        }
        
        string accNumber = ClsBankClient::ReadAccountNumber("Enter account number: ");
        while (ClsBankClient::isClientExists(accNumber))
        {
            cout << "Client with account number: " << accNumber << " already exists.\n\n";
            accNumber = ClsBankClient::ReadAccountNumber("Enter account number: ");
        }

        ClsBankClient Client = ClsBankClient::ClientObjectForAdding(accNumber);
        ReadClientInfo(Client);

        cout << "Do you want to confirm this operation [y/n]: \n";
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
                cout << "Client added successfully\n";
                Print(Client);
                break;
            }
        }
        else
        {
            cout << "Client dit not added\n";
        }
    }

public:
    static void ShowAddClientScreen()
    {
        Screen::DrawScreenHeader("Add Client Screen.");
        AddClient();
    }
};
