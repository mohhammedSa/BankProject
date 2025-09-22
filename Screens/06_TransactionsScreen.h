#include <iostream>
#include "./Transactions/DepositScreen.h"
#include "./Transactions/WithdrawScreen.h"
#include "./Transactions/TotalBalancesScreen.h"
#include "./Transactions/04_TransferScreen.h"
#include "./Transactions/05_TransferLogScreen.h"
using namespace std;

class ClsTransactionsScreen : protected Screen
{
private:
    enum enTransactions
    {
        eDeposit = 1,
        eWithdraw = 2,
        eTotalBalances = 3,
        eTransfer = 4,
        eTansferLog = 5,
        eExit = 6
    };

    static enTransactions ReadTransactionOption()
    {
        short choice;

        cout << "Choose what you want to do: ";
        cin >> choice;

        while (choice < 0 || choice > 5)
        {
            cout << "Enter a number between 1 and 6: ";
            cin >> choice;
        }
        return (enTransactions)choice;
    }

    static void Withdraw()
    {
        ClsWithdrawScreen::ShowWithdrawScreen();
    }
    static void Deposit()
    {
        ClsDepositScreen::ShowDepositScreen();
    }
    static void ShowTotalBalances()
    {
        ClsTotalBalancesScreen::ShowTotalBalancesScreen();
    }

    static void TransferScreen()
    {
        ClsTransferScreen::showTransferScreen();
    }

    static void ShowTeansferLogScreen()
    {
        ClsTransferLogScreen::ShwTransferLogScreen();
    }
    static void ExitTransactionMenu()
    {
    }

    static void RetunToTransactionsMenu()
    {
        cout << "Press any key to go back to main menu..." << flush;
        system("bash -c 'read'");
        TransactionMenu();
    }

    static void PerformTransactionOption(enTransactions option)
    {
        switch (option)
        {
        case enTransactions::eWithdraw:
            system("clear");
            Withdraw();
            RetunToTransactionsMenu();
            break;
        case enTransactions::eDeposit:
            system("clear");
            Deposit();
            RetunToTransactionsMenu();
            break;
        case enTransactions::eTotalBalances:
            system("clear");
            ShowTotalBalances();
            RetunToTransactionsMenu();
            break;
        case enTransactions::eTransfer:
            system("clear");
            TransferScreen();
            RetunToTransactionsMenu();
            break;
        case enTransactions::eTansferLog:
            system("clear");
            ShowTeansferLogScreen();
            RetunToTransactionsMenu();
            break;
        default:
            system("clear");
            ExitTransactionMenu();
            break;
        }
    }

    static void TransactionMenu()
    {
        system("clear");
        cout << "====================================\n";
        cout << "\tTransactions Menu\n";
        cout << "====================================\n";
        cout << "[1] Deposit.\n";
        cout << "[2] Withdraw.\n";
        cout << "[3] TotalBalances.\n";
        cout << "[4] Transfer\n";
        cout << "[5] Transfer Log\n";
        cout << "[6] Main Menu.\n";
        cout << "====================================\n";
        PerformTransactionOption(ReadTransactionOption());
    }

public:
    static void ShowTransactionsScreen()
    {
        if (!CheckAccessRight(ClsUser::enUserPermissions::enTransactions))
        {
            return;
        }
        DrawScreenHeader("\tTransactions Screen");
        TransactionMenu();
    }
};