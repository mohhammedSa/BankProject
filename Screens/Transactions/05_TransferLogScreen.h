#pragma ocne
#include <iostream>
#include <vector>

class ClsTransferLogScreen : Screen
{
private:
    static void transferLogScreen()
    {
        vector<ClsUser::TransferRegister> TransferLogs = ClsUser::LoadTransferRegister();
        string subtitle = to_string(TransferLogs.size()) + " Record(s).";

        DrawScreenHeader("Transfer Log Screen.", subtitle);
        cout << "-----------------------------------------------------------------------------------------------------------------------\n";
        cout << left << setw(16) << "Date"
             << setw(19) << "| Source accNumber"
             << setw(24) << "| Destination accNumber"
             << setw(17) << "| Source balance"
             << setw(22) << "| Destination balance"
             << setw(12) << "| Amount"
             << setw(10) << "| User";
        cout << "\n------------------------------------------------------------------------------------------------------------------------\n";
        for (ClsUser::TransferRegister R : TransferLogs)
        {
            cout << left << setw(16) << R.date
                 << "| " << setw(17) <<  R.sourceAccountNumber
                 << "| " << setw(22) <<  R.destinationAccountNumber
                 << "| " << setw(15) << R.sourceBalance
                 << "| " << setw(20) << R.destinationBalance
                 << "| " << setw(10) << R.amount
                 << "| " << setw(10) << R.username;
        }

        cout << "\n------------------------------------------------------------------------------------------------------------------------\n";
    }

public:
    static void ShwTransferLogScreen()
    {
        transferLogScreen();
    }
};
