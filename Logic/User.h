#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include "Person.h"
using namespace std;

string UserFileName = "./Files/Users_File.txt";
string RegisterLoginsFile = "./Files/RegisterLogins.txt";
string TranfserFile = "./Files/TransferRegister.txt";

class ClsUser : public ClsPerson
{
private:
    enum enUserMode
    {
        emptyMode = 1,
        addMode = 2,
        updateMode = 3
    };

    string _username, _password;
    enUserMode _UserMode;
    int _permissions;

    static ClsUser _EpmtyUserObject()
    {
        return ClsUser(enUserMode::emptyMode, "", "", "", "", "", "", 0);
    }

    void AddLineToFile(string line, string fileName)
    {
        fstream UserFile;
        UserFile.open(fileName, ios::out | ios::app);

        if (UserFile.is_open())
        {
            UserFile << line << "\n";
            UserFile.close();
        }
    }

    static vector<string> Split(string line, string delim = "#//#")
    {
        vector<string> vStrings;
        string word;
        int pos = 0;

        while ((pos = line.find(delim)) != delim.npos)
        {
            word = line.substr(0, pos);
            if (word != "")
            {
                vStrings.push_back(word);
            }
            line.erase(0, pos + delim.length());
        }
        if (line != "")
        {
            vStrings.push_back(line);
        }
        return vStrings;
    }

    string ConvertUserObjToLine(ClsUser User, string delim = "#//#")
    {
        return User.getUsername() + delim + Encrypred(User.getPassword()) + delim + to_string(User.getPermissions());
    }

    static ClsUser ConvertLineToUserObj(string line)
    {
        ClsUser User;
        vector<string> vUserInfoAsStrings = Split(line);

        User._UserMode = enUserMode::updateMode;
        User.setUsername(vUserInfoAsStrings[0]);
        User.setPassword(Decrypred(vUserInfoAsStrings[1]));
        User.setPermissions(stoi(vUserInfoAsStrings[2]));
        return User;
    }

    void ClearFile(string FileName)
    {
        fstream File;
        File.open(FileName, ios::out | ios::trunc);
        File.close();
    }

    /*     static void AddLineToFile(string FileName, string Line)
        {
            fstream ClientsFile;
            ClientsFile.open(FileName, ios::out | ios::app);

            if (ClientsFile.is_open())
            {
                ClientsFile << Line;
                ClientsFile << "\n";
                ClientsFile.close();
            }
        } */

    void _AddNewUser()
    {
        AddLineToFile(UserFileName, ConvertUserObjToLine(*this));
    }

    void _UpdateUserInfo()
    {
        vector<ClsUser> Users = LoadUsersFromFile();
        ClearFile(UserFileName);

        for (ClsUser &U : Users)
        {
            if (U.getUsername() == getUsername())
            {
                U = *this;
            }
        }

        fstream ClientsFile;
        ClientsFile.open(UserFileName, ios::out | ios::app);

        for (ClsUser &U : Users)
        {
            if (ClientsFile.is_open())
            {
                ClientsFile << ConvertUserObjToLine(U);
                ClientsFile << "\n";
            }
        }
        ClientsFile.close();
    }

    static string Encrypred(string password, short key = 2)
    {
        string EncryptedPAssword;
        for (char C : password)
        {
            EncryptedPAssword += char((int)C + key);
        }
        return EncryptedPAssword;
    }
    static string Decrypred(string password, short key = 2)
    {
        string DecryptedPAssword;
        for (char C : password)
        {
            DecryptedPAssword += char((int)C - key);
        }
        return DecryptedPAssword;
    }

public:
    enum enUserPermissions
    {
        enAllPermissions = 0,
        enShowClientsList = 1,
        enAddClient = 2,
        enDeleteClient = 4,
        enUpdateClinet = 8,
        enFindClient = 16,
        enTransactions = 32,
        enManageUSers = 64,
        enShowLoginRegister = 128
    };

    struct LoginRegister
    {
        string enTime;
        string enUsername;
        string enPassword;
        int enPermissions;
    };

    ClsUser(enUserMode userMode, string firstName, string lastName, string email, string phoneNumber, string username, string password, int permission) : ClsPerson(firstName, lastName, email, phoneNumber)
    {
        _UserMode = userMode;
        _username = username;
        _password = password;
        _permissions = permission;
    }

    ClsUser() {}

    static string ReadUsername()
    {
        string username;
        cout << "Enter username: ";
        cin >> username;
        return username;
    }

    static string ReadPassword()
    {
        string password;
        cout << "Enter password: ";
        cin >> password;
        return password;
    }

    static void ReadUserInfo(string username, ClsUser &User)
    {
        User.setUsername(username);

        cout << "Enter password: ";
        string password;
        cin >> password;
        User.setPassword(password);

        User.setPermissions(ClsUser::ReadUserPermissions());
    }

    static void ReadUpdatedUserInfo(string username, ClsUser &User)
    {
        cout << "\nEnter password: ";
        string password;
        cin >> password;
        User.setPassword(password);

        User.setPermissions(ClsUser::ReadUserPermissions());
    }

    static int ReadUserPermissions()
    {
        short Permissions = 0;

        char answer;
        cout << "Do you want to give full access: ";
        cin >> answer;

        if (answer == tolower('y'))
        {
            return ClsUser::enUserPermissions::enAllPermissions;
        }
        else
        {
            cout << "Do you want to give clients list access: ";
            cin >> answer;

            if (answer == tolower('y'))
            {
                Permissions += ClsUser::enUserPermissions::enShowClientsList;
            }

            cout << "Do you want to give add client access: ";
            cin >> answer;

            if (answer == tolower('y'))
            {
                Permissions += ClsUser::enUserPermissions::enAddClient;
            }
            cout << "Do you want to give delete client access: ";
            cin >> answer;

            if (answer == tolower('y'))
            {
                Permissions += ClsUser::enUserPermissions::enDeleteClient;
            }
            cout << "Do you want to give update client access: ";
            cin >> answer;

            if (answer == tolower('y'))
            {
                Permissions += ClsUser::enUserPermissions::enUpdateClinet;
            }
            cout << "Do you want to give find client access: ";
            cin >> answer;

            if (answer == tolower('y'))
            {
                Permissions += ClsUser::enUserPermissions::enFindClient;
            }
            cout << "Do you want to give transactions access: ";
            cin >> answer;

            if (answer == tolower('y'))
            {
                Permissions += ClsUser::enUserPermissions::enTransactions;
            }

            cout << "Do you want to give manage users access: ";
            cin >> answer;

            if (answer == tolower('y'))
            {
                Permissions += ClsUser::enUserPermissions::enManageUSers;
            }

            cout << "Do you want to give shw login register access: ";
            cin >> answer;

            if (answer == tolower('y'))
            {
                Permissions += ClsUser::enUserPermissions::enShowLoginRegister;
            }
        }

        return Permissions;
    }

    static ClsUser _EpmtyUserObjectForAdd(string username)
    {
        return ClsUser(enUserMode::addMode, "", "", "", "", username, "", 0);
    }

    bool iUserEmpty()
    {
        return _UserMode == enUserMode::emptyMode;
    }

    void setUserMode(enUserMode userMode)
    {
        _UserMode = userMode;
    }

    void setUsername(string userName)
    {
        _username = userName;
    }

    string getUsername()
    {
        return _username;
    }

    void setPassword(string password)
    {
        _password = password;
    }

    string getPassword()
    {
        return _password;
    }

    void setPermissions(int permissions)
    {
        _permissions = permissions;
    }

    int getPermissions()
    {
        return _permissions;
    }

    bool isHasPermission(enUserPermissions Permission)
    {
        if (this->getPermissions() == enUserPermissions::enAllPermissions)
        {
            return true;
        }
        if ((Permission & this->getPermissions()) == Permission)
        {
            return true;
        }
        else
            return false;
    }

    static vector<string> LoadLinesFromFile(string filename)
    {
        vector<string> Lines;
        fstream File;
        File.open(filename, ios::in);

        if (File.is_open())
        {
            string line;
            while (getline(File, line))
            {
                Lines.push_back(line);
            }
            File.close();
        }
        return Lines;
    }

    static vector<ClsUser> LoadUsersFromFile()
    {
        vector<ClsUser> Users;
        vector<string> Lines = LoadLinesFromFile(UserFileName);

        for (string line : Lines)
        {
            Users.push_back(ConvertLineToUserObj(line));
        }
        return Users;
    }

    static ClsUser Find(string username)
    {
        ClsUser User;
        fstream UserFile;
        UserFile.open(UserFileName, ios::in);

        if (UserFile.is_open())
        {
            string line;
            while (getline(UserFile, line))
            {
                User = ConvertLineToUserObj(line);
                if (username == User.getUsername())
                {
                    UserFile.close();
                    return User;
                }
            }
        }
        return ClsUser::_EpmtyUserObject();
    }

    static ClsUser Find(string username, string password)
    {
        ClsUser User;
        fstream UserFile;
        UserFile.open(UserFileName, ios::in);

        if (UserFile.is_open())
        {
            string line;
            while (getline(UserFile, line))
            {
                User = ConvertLineToUserObj(line);
                if (username == User.getUsername() && password == User.getPassword())
                {
                    UserFile.close();
                    return User;
                }
            }
        }
        return ClsUser::_EpmtyUserObject();
    }

    static bool isUserExists(string username)
    {
        return !Find(username).iUserEmpty();
    }

    enum enSaveResult
    {
        svSucceeded = 1,
        svFailedEmptyObj = 2,
        svFailedAccountNumberExists = 3
    };

    void PrintUserInfo()
    {
        cout << "\nUser info: \n";
        cout << "Username: " << getUsername() << "\n";
        cout << "Password: " << getPassword() << "\n";
        cout << "permissions: " << getPermissions() << "\n\n";
    }

    enSaveResult Save()
    {
        switch (_UserMode)
        {
        case enUserMode::emptyMode:
            return enSaveResult::svFailedEmptyObj;

        case enUserMode::addMode:
            _AddNewUser();
            _UserMode = enUserMode::updateMode;
            return enSaveResult::svSucceeded;

        case enUserMode::updateMode:
            _UpdateUserInfo();
            return enSaveResult::svSucceeded;

        default:
            return enSaveResult::svFailedEmptyObj;
        }
    }

    bool DeleteUser()
    {
        vector<ClsUser> Users = LoadUsersFromFile();
        ClearFile(UserFileName);

        fstream UsersFile;
        UsersFile.open(UserFileName, ios::out | ios::app);

        for (ClsUser &U : Users)
        {
            if (U.getUsername() != getUsername())
            {
                if (UsersFile.is_open())
                {
                    UsersFile << ConvertUserObjToLine(U);
                    UsersFile << "\n";
                }
            }
        }
        UsersFile.close();

        *this = _EpmtyUserObject();
        return true;
    }

    struct TransferRegister
    {
        string date;
        string sourceAccountNumber;
        string destinationAccountNumber;
        int amount;
        int sourceBalance;
        int destinationBalance;
        string username;
    };

    void registerTransfer(string date, string sourceAccountNumber, string destinationAccountNumber, int amount, int sourceBalance, int destinationBalance, string username, string delim = "#//#")
    {
        string line = date + delim + sourceAccountNumber + delim + destinationAccountNumber + delim + to_string(amount) + delim + to_string(sourceBalance) + delim + to_string(destinationBalance) + delim + username;
        AddLineToFile(line, TranfserFile);
    }

    static TransferRegister ConvertLineToTransferRegister(string line)
    {
        TransferRegister TransferRegister;
        vector<string> vSrtings = Split(line);

        TransferRegister.date = vSrtings[0];
        TransferRegister.sourceAccountNumber = vSrtings[1];
        TransferRegister.destinationAccountNumber = vSrtings[2];
        TransferRegister.amount = stoi(vSrtings[3]);
        TransferRegister.sourceBalance = stoi(vSrtings[4]);
        TransferRegister.destinationBalance = stoi(vSrtings[5]);
        TransferRegister.username = vSrtings[6];
        return TransferRegister;
    }

    static vector<TransferRegister> LoadTransferRegister()
    {
        vector<TransferRegister> TransferRegister;
        vector<string> Lines = LoadLinesFromFile(TranfserFile);

        for (string &l : Lines)
        {
            TransferRegister.push_back(ConvertLineToTransferRegister(l));
        }
        return TransferRegister;
    }

    void registerLogins(string username, string password, string date, short permissions, string delim = "#//#")
    {
        string line = date + delim + username + delim + Encrypred(password) + delim + to_string(permissions);
        AddLineToFile(line, RegisterLoginsFile);
    }

    static LoginRegister ConvertLineToLoginRegister(string line)
    {
        LoginRegister Register;
        vector<string> vString = Split(line);

        Register.enTime = vString[0];
        Register.enUsername = vString[1];
        Register.enPassword = Decrypred(vString[2]);
        Register.enPermissions = stoi(vString[3]);

        return Register;
    }

    static vector<LoginRegister> LoadLoginsRegister()
    {
        vector<LoginRegister> LoginsRegister;
        vector<string> Lines = LoadLinesFromFile(RegisterLoginsFile);

        for (string &l : Lines)
        {
            LoginsRegister.push_back(ConvertLineToLoginRegister(l));
        }
        return LoginsRegister;
    }
};