#include <iostream>
using namespace std;

class ClsTotalBalancesScreen : protected Screen
{
private:
    static void ShowTotalBalances()
    {
        vector<ClsBankClient> Clients = ClsBankClient::LoadClientsFromFile();
        string subTitle = "    (" + to_string(Clients.size()) + ") Client" + ((Clients.size() > 1) ? "s" : "");
        DrawScreenHeader("Total Balances screen.", subTitle);

        cout << "---------------------------------------------------------------\n";
        cout << "| " << left << setw(15) << "Account Number";
        cout << "| " << left << setw(15) << "First name";
        cout << "| " << left << setw(15) << "Last name";
        cout << "| " << left << setw(15) << "Balance";
        cout << "\n---------------------------------------------------------------\n";

        if (Clients.size() == 0)
        {
            cout << "\t\t\tNo Clients Available.\n";
        }
        else
            for (ClsBankClient C : Clients)
            {
                cout << "| " << left << setw(15) << C.GetAccountNumber();
                cout << "| " << left << setw(15) << C.getFirstName();
                cout << "| " << left << setw(15) << C.getLastName();
                cout << "| " << left << setw(15) << C.GetBalance() << "\n";
            }
        cout << "---------------------------------------------------------------";
        cout << "\n"
             << right << setw(57) << "Total Balances: " << ClsBankClient::TotalBalances() << "\n\n";
    }

public:
    static void ShowTotalBalancesScreen()
    {
        ShowTotalBalances();
    }
};
