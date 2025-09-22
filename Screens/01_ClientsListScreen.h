#include <iostream>
#include <iomanip>
#include "../Logic/Client.h"
#include "../Logic/User.h"
#include "../Global.h"
using namespace std;

class ClsClientsListScreen : protected Screen
{
private:
    static void ClientsList()
    {
        if (!CheckAccessRight(ClsUser::enUserPermissions::enShowClientsList))
        {
            return;
        }
        vector<ClsBankClient> Clients = ClsBankClient::LoadClientsFromFile();
        string subTitle = "(" + to_string(Clients.size()) + ") Client" + ((Clients.size() > 1) ? "s." : ".");
        DrawScreenHeader("Clients List screen.", subTitle);
        cout << "----------------------------------------------------------------------------------------------------------------\n";

        cout << "| " << left << setw(15) << "Account Number";
        cout << "| " << left << setw(15) << "First name";
        cout << "| " << left << setw(15) << "Last name";
        cout << "| " << left << setw(15) << "Phone Number";
        cout << "| " << left << setw(15) << "Email";
        cout << "| " << left << setw(15) << "PinCode";
        cout << "| " << left << setw(15) << "Balance";
        cout << "\n----------------------------------------------------------------------------------------------------------------\n";

        if (Clients.size() == 0)
        {
            cout << "\t\t\t\t\tNo Clients Available.\n";
        }
        else
            for (ClsBankClient C : Clients)
            {
                cout << "| " << left << setw(15) << C.GetAccountNumber();
                cout << "| " << left << setw(15) << C.getFirstName();
                cout << "| " << left << setw(15) << C.getLastName();
                cout << "| " << left << setw(15) << C.getPhoneNumber();
                cout << "| " << left << setw(15) << C.getEmail();
                cout << "| " << left << setw(15) << C.GetPinCode();
                cout << "| " << left << setw(15) << C.GetBalance() << "\n";
            }
        cout << "----------------------------------------------------------------------------------------------------------------\n";
    }

public:
    static void ShowClientsList()
    {
        ClientsList();
    }
};