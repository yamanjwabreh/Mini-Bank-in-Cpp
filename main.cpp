#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include<iomanip>
#include <limits>
using namespace std;

struct sFileInfo {
    string Link;
    string Seperator;
};
struct sClient
{
    string AccountNumber;
    string PinCode;
    string ClientName;
    string PhoneNumber;
    double AccountBalance;
};
struct sUser
{
    string UserName;
    string Password;
    int Permission;
};
enum enMainMenuOption {
    enShowClientsList = 1,
    enAddNewClient = 2,
    enDeleteClient = 3,
    enUpdateClient = 4,
    enFindClient = 5,
    enTransactions = 6,
    enManageUsers = 7,
    enLogOut = 8,
};
enum enTransactionMenuOption {
    enTotalBalances = 1,
    enDeposit = 2,
    enWithdraw = 3,
    enMainMenu = 4,
};
enum enManageUsersMenuOption {
    enShowUsersList = 1,
    enAddNewUser = 2,
    enDeleteUser = 3,
    enUpdateUser = 4,
    enFindUser = 5,
    enMainMenuFromMU = 6,
};
//Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read//
bool AskYesOrNo(string Message) {
    char Choice = 'N';
    cout << Message;
    cin >> Choice;
    return (toupper(Choice) == 'Y') ? true : false;
}
short ReadNumberOption()
{
    short Choice;
    while (!(cin >> Choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input, enter a number: ";
    }
    return Choice;
}
string ReadString(string Message) {
    string String;
    cout << Message;
    cin >> String;
    return String;
}
string ReadAccountNumber(string Message) {
    cout << Message;
    string AccountNumber;
    cin >> AccountNumber;
    return AccountNumber;
}
double ReadAmount(string Message) {
    double Amount;
    cout << Message;
    while (!(cin >> Amount) || Amount <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nInvalid Input , Enter A Positive Number :";
    }
    return Amount;
}
sClient ReadClient() {
    sClient Clinet;
    cout << "Enter Account Number ? " << endl;
    getline(cin >> ws, Clinet.AccountNumber);
    cout << "\nEnter PinCode ? " << endl;
    getline(cin, Clinet.PinCode);
    cout << "\nEnter Client Name ? " << endl;
    getline(cin, Clinet.ClientName);
    cout << "\nEnter PhoneNumber ? " << endl;
    getline(cin, Clinet.PhoneNumber);
    cout << "\nEnter AccBalance ? " << endl;
    cin >> Clinet.AccountBalance;

    return Clinet;
}
sUser ReadUsernameAndPassword() {
    sUser User;
    User.UserName = ReadString("Enter User Name :");
    User.Password = ReadString("Enter User Password :");
    User.Permission = 0;
    return User;
}
short ReadUserPermission() {
    short PermissionValue = 0;
    if (AskYesOrNo("Do You Want Give User Full Access ? y/n ?"))
        return -1;
    cout << "Do You Want Give User Access To :" << endl;
    if (AskYesOrNo("Show Client List ? y/n ?"))
        PermissionValue += 1;
    if (AskYesOrNo("Add New Client ? y/n ?"))
        PermissionValue += 2;
    if (AskYesOrNo("Delete Client ? y/n ?"))
        PermissionValue += 4;
    if (AskYesOrNo("Update Client ? y/n ?"))
        PermissionValue += 8;
    if (AskYesOrNo("Find Client ? y/n ?"))
        PermissionValue += 16;
    if (AskYesOrNo("Transactions ? y/n ?"))
        PermissionValue += 32;
    if (AskYesOrNo("Manage Users ? y/n ?"))
        PermissionValue += 64;

    return PermissionValue;
}
//Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read-Read//

void PauseScreen()
{
    cout << "\n\nPress ENTER to Continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

vector <string> SeparateStringToVector(string String, string Seperator) {
    vector <string> vData;
    string Word;
    short SeperatorSize = Seperator.size();
    for (int i = 0; i < String.length(); i++) {
        Word += String[i];
        if (Word.size() >= SeperatorSize && Word.substr(Word.size() - SeperatorSize) == Seperator) {
            vData.push_back(Word.substr(0, (Word.size() - SeperatorSize)));
            Word = "";
        }
    }
    if (!Word.empty())
        vData.push_back(Word);
    return vData;
}
bool SearchClientByAccountNumber(vector <sClient>& vCLients, string AccountNumber) {
    for (sClient Client : vCLients) {
        if (Client.AccountNumber == AccountNumber)
            return true;
    }
    return false;
}
bool SearchUserByUsernameAndPassword(vector <sUser>& vUsers, sUser& ScreenEnterdUser) {
    for (sUser& User : vUsers) {
        if (User.UserName == ScreenEnterdUser.UserName && User.Password == ScreenEnterdUser.Password) {
            ScreenEnterdUser.Permission = User.Permission;
            return true;
        }
    }
    return false;
}
bool SearchUserByUsername(vector <sUser>& vUsers, string ScreenEnterdUserName) {
    for (sUser& User : vUsers) {
        if (User.UserName == ScreenEnterdUserName) {
            return true;
        }
    }
    return false;
}

void PrintClientCard(sClient Client) {
    cout << "\nThe Following Client Details :" << endl;
    cout << "---------------------------" << endl;
    cout << "Account Number : " << Client.AccountNumber << endl;
    cout << "PIN Code       : " << Client.PinCode << endl;
    cout << "Client Name    : " << Client.ClientName << endl;
    cout << "Phone Number   : " << Client.PhoneNumber << endl;
    cout << "Account Balance: " << Client.AccountBalance << endl;
    cout << "---------------------------" << endl;
}
bool SearchClientAndPrintCard(vector <sClient>& vClient, string AccountNumber) {

    for (sClient Client : vClient) {
        if (Client.AccountNumber == AccountNumber) {
            cout << "\nClient Found !" << endl;
            PrintClientCard(Client);
            return true;
        }
    }
    return false;
}
void PrintUserCard(sUser User) {
    cout << "\nThe Following User Details :" << endl;
    cout << "---------------------------" << endl;
    cout << "User Name      : " << User.UserName << endl;
    cout << "Password       : " << User.Password << endl;
    cout << "Permission     : " << User.Permission << endl;
    cout << "---------------------------" << endl;
}
bool SearchUserAndPrintUserCard(vector <sUser>& vUser, string UserName) {

    for (sUser User : vUser) {
        if (User.UserName == UserName) {
            cout << "\nUser Found !" << endl;
            PrintUserCard(User);
            return true;
        }
    }
    return false;
}

string ConvertRecordToLine(sClient Client, string Seperator) {
    string Line;
    Line += Client.AccountNumber + Seperator;
    Line += Client.PinCode + Seperator;
    Line += Client.ClientName + Seperator;
    Line += Client.PhoneNumber + Seperator;
    Line += to_string(Client.AccountBalance);
    return Line;
}
void SaveVectorToFile(sFileInfo File, vector <sClient> vClient) {
    fstream MyFile;
    MyFile.open(File.Link, ios::out);
    if (MyFile.is_open()) {
        for (sClient Client : vClient) {
            MyFile << ConvertRecordToLine(Client, File.Seperator) << endl;

        }
    }
    MyFile.close();
}
string ConvertUserRecordToLine(sUser User, string Seperator) {
    string Line;
    Line += User.UserName + Seperator;
    Line += User.Password + Seperator;
    Line += to_string(User.Permission);
    return Line;
}
void SaveUserVetorToFile(sFileInfo File, vector <sUser>& vUser) {
    fstream MyFile;
    MyFile.open(File.Link, ios::out);
    if (MyFile.is_open()) {
        for (sUser User : vUser) {
            MyFile << ConvertUserRecordToLine(User, File.Seperator) << endl;
        }
    }
    MyFile.close();
}


//7-7-7-7-7-7
//5-5-5
void FindUser(vector <sUser>& vUser) {
    do {
        system("cls");
        cout << "==========================" << endl;
        cout << "       Find User" << endl;
        cout << "==========================" << endl;

        string UserName = ReadString("Enter User Name ?");

        if (!SearchUserAndPrintUserCard(vUser, UserName)) {
            cout << "\nUser Not Found !" << endl;
        }

    } while (AskYesOrNo("\nDo You Want To Search Another User Y/N ?"));

}
//5-5-5
//4-4-4
void UpdateUser(sFileInfo File, vector <sUser>& vUser) {
    system("cls");
    cout << "==========================" << endl;
    cout << "       Update User" << endl;
    cout << "==========================" << endl;

    string UserName = ReadString("Enter User Name ?");

    if (SearchUserAndPrintUserCard(vUser, UserName)) {
        if (AskYesOrNo("Do You Want To Update This User ? y/n ?")) {

            for (sUser& User : vUser)
            {
                if (User.UserName == UserName)
                {
                    User.Password = ReadString("Enter New User Password :");
                    User.Permission = ReadUserPermission();
                    SaveUserVetorToFile(File, vUser);
                    cout << "\nUser Updated Succesfully !" << endl;
                    return;
                }
            }
        }

    }
    else
        cout << "\nUser Not Found !" << endl;
}
//4-4-4
//3-3-3
void DeleteUser(sFileInfo File, vector <sUser>& vUser) {
    system("cls");
    cout << "==========================" << endl;
    cout << "       Delete User" << endl;
    cout << "==========================" << endl;

    string UserName = ReadString("Enter User Name ?");

    if (SearchUserAndPrintUserCard(vUser, UserName)) {
        if (AskYesOrNo("Do You Want To Delete This User ? y/n ?")) {
            for (int i = 0; i < vUser.size(); i++)
            {
                if (vUser[i].UserName == UserName)
                {
                    vUser.erase(vUser.begin() + i);
                    SaveUserVetorToFile(File, vUser);
                    cout << "\nUser Deleted Successfully !" << endl;
                    return;
                }
            }
        }
    }
    else
        cout << "\nUser Not Found !" << endl;
}
//3-3-3
//
//2-2-2
void AddNewUser(sFileInfo File, vector <sUser>& vUser) {
    do {
        system("cls");
        cout << "==========================\n";
        cout << "        Add User\n";
        cout << "==========================\n";
        string UserName = ReadString("Read UserName :");

        if (SearchUserByUsername(vUser, UserName)) {
            cout << "\nUser [" << UserName << "] already exists!\n";
        }
        else {
            sUser User;
            User.UserName = UserName;
            User.Password = ReadString("Read Password :");
            User.Permission = ReadUserPermission();
            vUser.push_back(User);
            SaveUserVetorToFile(File, vUser);
            cout << "\nUser Added Successfully!";
        }

    } while (AskYesOrNo("\nDo You Want To Add More Users Y/N ?"));
}
//2-2-2
//
//1-1-1
void PrintUserRecordLine(sUser User) {
    cout << "| " << left << setw(17) << User.UserName
        << "| " << setw(12) << User.Password
        << "| " << setw(37) << User.Permission
        << endl;
}
void PrintAllUserScreen(vector <sUser>& sUsers) {
    system("cls");
    cout << "                                    Client's List : Of (" << sUsers.size() << ") Clients's " << endl;
    cout << "-----------------------------------------------------------------------------------------------------------" << endl;
    cout << "| UserName         | Password    | Permissions                          " << endl;
    cout << "-----------------------------------------------------------------------------------------------------------" << endl;
    for (sUser Record : sUsers) {
        PrintUserRecordLine(Record);
    }
    cout << "-----------------------------------------------------------------------------------------------------------" << endl;
}
//1-1-1
//7-7-7-7-7-7

//6-6-6-6-6-6
//
//3-3-3
void PerformWithdraw(sFileInfo File, vector <sClient>& vClient) {
    do {
        system("cls");
        cout << "==========================" << endl;
        cout << "       Withdraw Screen" << endl;
        cout << "==========================" << endl;

        string AccountNumber = ReadAccountNumber("Enter Account Number ?");

        if (SearchClientAndPrintCard(vClient, AccountNumber)) {
            for (sClient& Client : vClient) {
                if (Client.AccountNumber == AccountNumber) {
                    double Amount = 0;
                    Amount = ReadAmount("Enter Amount To Withdraw :");
                    if (Amount <= Client.AccountBalance) {
                        if (AskYesOrNo("\nDo You Want To Preform This Transaction Y/N ?")) {
                            Client.AccountBalance -= Amount;
                            SaveVectorToFile(File, vClient);
                            cout << "\nClient Withdraw [" << Amount << "] Succesfully !" << endl;
                            cout << "\nClient Has [" << Client.AccountBalance << "] Total Balance !" << endl;
                            return;
                        }
                        else
                            break;
                    }
                    else {
                        cout << "Amount Exceeds Balance , You Just Have [" << Client.AccountBalance << "]" << endl;
                        break;
                    }
                }
            }
        }
        else
            cout << "Client Not Found !" << endl;
    } while (AskYesOrNo("\nDo You Want To Search Another Client Y/N ?"));
}
//3-3-3
//
//2-2-2
void PerformDeposit(sFileInfo File, vector <sClient>& vClient) {

    do {
        system("cls");
        cout << "==========================" << endl;
        cout << "       Deposit Screen" << endl;
        cout << "==========================" << endl;

        string AccountNumber = ReadAccountNumber("Enter Account Number ?");

        if (SearchClientAndPrintCard(vClient, AccountNumber)) {

            for (sClient& Client : vClient) {

                if (Client.AccountNumber == AccountNumber) {
                    double Amount = ReadAmount("Enter Amount To Deposit :");

                    if (AskYesOrNo("\nDo You Want To Preform This Transaction Y/N ?")) {
                        Client.AccountBalance += Amount;
                        SaveVectorToFile(File, vClient);
                        cout << "\nClient Deposit [" << Amount << "] Succesfully !" << endl;
                        cout << "\nClient Has [" << Client.AccountBalance << "] Total Balance !" << endl;
                        return;
                    }
                }
            }
        }
        else
            cout << "Client Not Found !" << endl;
    } while (AskYesOrNo("\nDo You Want To Search Another Client Y/N ?"));

}
//2-2-2
//
//1-1-1
void PrintClientRecordBalanceLine(sClient Client) {
    cout << "| " << left << setw(25) << Client.AccountNumber
        << "| " << setw(47) << Client.ClientName
        << "| " << setw(12) << Client.AccountBalance
        << endl;
}
void PrintClientsBalancesScreen(vector <sClient>& vClient) {
    system("cls");
    double TotalBalance = 0;
    cout << "                                    Balances List : Of (" << vClient.size() << ") Clients " << endl;
    cout << "-----------------------------------------------------------------------------------------------------------" << endl;
    cout << "| Account Number           | Client Name                                    | Balance                      " << endl;
    cout << "-----------------------------------------------------------------------------------------------------------" << endl;
    for (sClient Client : vClient) {
        PrintClientRecordBalanceLine(Client);
        TotalBalance += Client.AccountBalance;
    }
    cout << "                                                Total Balances :" << TotalBalance << endl;
    cout << "-----------------------------------------------------------------------------------------------------------" << endl;
}
//1-1-1
//
//6-6-6-6-6-6

//5-5-5
void FindClient(sFileInfo File, vector <sClient>& vClient) {
    do {
        system("cls");
        cout << "==========================" << endl;
        cout << "       Find Client" << endl;
        cout << "==========================" << endl;

        string AccountNumber = ReadAccountNumber("Enter Account Number ?");

        if (!SearchClientAndPrintCard(vClient, AccountNumber)) {
            cout << "\nAccount Not Found !" << endl;
        }
    } while (AskYesOrNo("\nDo You Want To Search Another Client Y/N ?"));

}
//5-5-5
//
//4-4-4
void UpdateClient(sFileInfo File, vector <sClient>& vClient) {
    system("cls");
    cout << "==========================" << endl;
    cout << "       Update Client" << endl;
    cout << "==========================" << endl;

    string AccountNumber = ReadAccountNumber("Enter Account Number ?");

    if (SearchClientAndPrintCard(vClient, AccountNumber)) {
        if (AskYesOrNo("\nDo You Want To Update This Client Y/N ?")) {
            for (sClient& Client : vClient)
            {
                if (Client.AccountNumber == AccountNumber)
                {
                    Client = ReadClient();
                    SaveVectorToFile(File, vClient);
                    cout << "\nClient Updated Succesfully !" << endl;
                    return;
                }
            }
        }
    }
    else
        cout << "\nClient Not Found !" << endl;
}
//4-4-4
//
//3-3-3
void DeleteClient(sFileInfo File, vector <sClient>& vClient) {
    system("cls");
    cout << "==========================" << endl;
    cout << "       Delete Client" << endl;
    cout << "==========================" << endl;

    string AccountNumber = ReadAccountNumber("Enter Account Number ?");

    if (SearchClientAndPrintCard(vClient, AccountNumber)) {
        if (AskYesOrNo("\nDo You Want To Delete This Client Y/N ?")) {
            for (int i = 0; i < vClient.size(); i++)
            {
                if (vClient[i].AccountNumber == AccountNumber)
                {
                    vClient.erase(vClient.begin() + i);
                    SaveVectorToFile(File, vClient);
                    cout << "\nClient Deleted Successfully !" << endl;
                    return;
                }
            }
        }
    }
    else
        cout << "\nClient Not Found !" << endl;
}
//3-3-3
// 
//2-2-2
void AddNewClient(sFileInfo File, vector <sClient>& vClient) {
    do {
        system("cls");
        cout << "==========================\n";
        cout << "        Add Client\n";
        cout << "==========================\n";
        sClient Client = ReadClient();

        if (SearchClientByAccountNumber(vClient, Client.AccountNumber)) {
            cout << "\nClient with [ " << Client.AccountNumber << " ] already exists!\n";
        }
        else {
            vClient.push_back(Client);
            SaveVectorToFile(File, vClient);
            cout << "\nClient Added Successfully!";
        }

    } while (AskYesOrNo("\nDo You Want To Add More Clients Y/N ?"));
}
//2-2-2
//
//1-1-1
void PrintClientRecordLine(sClient Client) {
    cout << "| " << left << setw(17) << Client.AccountNumber
        << "| " << setw(12) << Client.PinCode
        << "| " << setw(37) << Client.ClientName
        << "| " << setw(16) << Client.PhoneNumber
        << "| " << setw(12) << Client.AccountBalance
        << endl;
}
void PrintAllClientScreen(vector <sClient>& vClient) {
    system("cls");
    cout << "                                    Client's List : Of (" << vClient.size() << ") Clients's " << endl;
    cout << "-----------------------------------------------------------------------------------------------------------" << endl;
    cout << "| Account Number   | PIN Code    | Client Name                          | Phone Number    | Balance        " << endl;
    cout << "-----------------------------------------------------------------------------------------------------------" << endl;
    for (sClient Record : vClient) {
        PrintClientRecordLine(Record);
    }
    cout << "-----------------------------------------------------------------------------------------------------------" << endl;
}
//1-1-1
//
//*******************************************************************************************************************//
sClient ConvertClientLineToRecord(string Line, string Seperator) {
    sClient Client;
    vector <string> vClientData = SeparateStringToVector(Line, Seperator);
    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.ClientName = vClientData[2];
    Client.PhoneNumber = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);

    return Client;
}
sUser ConvertUserLineToRecord(string Line, string Seperator) {
    sUser User;
    vector <string> vUserData = SeparateStringToVector(Line, Seperator);
    User.UserName = vUserData[0];
    User.Password = vUserData[1];
    User.Permission = stod(vUserData[2]);

    return User;

}
vector <sClient> GetAllClientsRecordsFromFile(sFileInfo File) {
    vector <sClient> vClient;
    string Line;
    fstream MyFile;
    MyFile.open(File.Link, ios::in);
    if (MyFile.is_open()) {
        while (getline(MyFile, Line)) {
            if (!Line.empty())
                vClient.push_back(ConvertClientLineToRecord(Line, File.Seperator));
        }
        MyFile.close();
    }
    return vClient;
}
vector <sUser> GetAllUsersRecordsFromFile(sFileInfo File) {
    vector <sUser> vUser;
    string Line;
    fstream MyFile;
    MyFile.open(File.Link, ios::in);
    if (MyFile.is_open()) {
        while (getline(MyFile, Line)) {
            if (!Line.empty())
                vUser.push_back(ConvertUserLineToRecord(Line, File.Seperator));
        }
        MyFile.close();
    }
    return vUser;
}
//*******************************************************************************************************************//

//Main Use-Main Use-Main Use
void RunManageUsersScreen() {
    system("cls");
    cout << "=======================================================" << endl;
    cout << "\t\t  Manage Users Screen" << endl;
    cout << "=======================================================" << endl;
    cout << endl << "\t\t[1] Show Users List." << endl
        << "\t\t[2] Add New User." << endl
        << "\t\t[3] Delete User." << endl
        << "\t\t[4] Update User." << endl
        << "\t\t[5] Find User." << endl
        << "\t\t[6] Main Menu." << endl;
    cout << "=======================================================" << endl;
    cout << "Choose What Do You Want To Do [1] to [6] ? ";
}
void RunManageUsers(sFileInfo File, vector <sUser>& sUsers) {
    bool Continue = true;
    do {
        RunManageUsersScreen();
        enManageUsersMenuOption Option = enManageUsersMenuOption(ReadNumberOption());

        switch (Option) {
        case(enShowUsersList):
            PrintAllUserScreen(sUsers);
            PauseScreen();
            break;
        case(enAddNewUser):
            AddNewUser(File, sUsers);
            PauseScreen();
            break;
        case(enDeleteUser):
            DeleteUser(File, sUsers);
            PauseScreen();
            break;
        case(enUpdateUser):
            UpdateUser(File, sUsers);
            PauseScreen();
            break;
        case(enFindUser):
            FindUser(sUsers);
            PauseScreen();
            break;
        case(enMainMenuFromMU):
            Continue = false;
            break;
        default:
            cout << "Invalid choice!";
            PauseScreen();
        }
    } while (Continue);

}
//Main Use-Main Use-Main Use


//Main Use-Main Use-Main Use
void RunTransactionsScreen() {
    system("cls");
    cout << "=======================================================" << endl;
    cout << "\t\t  Main Menue Screen" << endl;
    cout << "=======================================================" << endl;
    cout << endl << "\t\t[1] Total Balances." << endl
        << "\t\t[2] Deposit." << endl
        << "\t\t[3] Withdraw." << endl
        << "\t\t[4] Main Menu." << endl;
    cout << "=======================================================" << endl;
    cout << "Choose What Do You Want To Do [1] to [4] ? ";

}
void RunTransactions(sFileInfo File, vector <sClient>& vClient) {
    bool Continue = true;
    do {
        RunTransactionsScreen();
        enTransactionMenuOption Option = enTransactionMenuOption(ReadNumberOption());

        switch (Option) {
        case(enTotalBalances):
            PrintClientsBalancesScreen(vClient);
            PauseScreen();
            break;
        case(enDeposit):
            PerformDeposit(File, vClient);
            PauseScreen();
            break;

        case(enWithdraw):
            PerformWithdraw(File, vClient);
            PauseScreen();
            break;
        case(enMainMenu):
            Continue = false;
            break;
        default:
            cout << "Invalid choice!";
            PauseScreen();
        }
    } while (Continue);
}
//Main Use-Main Use-Main Use

//Main Use-Main Use-Main Use
void DenyAccessScreen() {
    system("cls");
    cout << "===========================================" << endl;
    cout << "\tAccess Denied \n\tYou Dont Have Permission On This Menu\n\tContact Your Admin To Get Permission." << endl;
    cout << "===========================================" << endl;
}
bool RunMainProgram(sFileInfo File, sFileInfo UsersFile, vector <sClient>& vClients, sUser LoggedInUser, vector <sUser>& sUsers) {

    enMainMenuOption Option = enMainMenuOption(ReadNumberOption());
    switch (Option) {
    case(enShowClientsList):
        if (LoggedInUser.Permission & 1)
            PrintAllClientScreen(vClients);
        else
            DenyAccessScreen();
        PauseScreen();
        return true;
    case(enAddNewClient):
        if (LoggedInUser.Permission & 2)
            AddNewClient(File, vClients);
        else
            DenyAccessScreen();
        PauseScreen();
        return true;
    case(enDeleteClient):
        if (LoggedInUser.Permission & 4)
            DeleteClient(File, vClients);
        else
            DenyAccessScreen();
        PauseScreen();
        return true;
    case(enUpdateClient):
        if (LoggedInUser.Permission & 8)
            UpdateClient(File, vClients);
        else
            DenyAccessScreen();
        PauseScreen();
        return true;
    case(enFindClient):
        if (LoggedInUser.Permission & 16)
            FindClient(File, vClients);
        else
            DenyAccessScreen();
        PauseScreen();
        return true;
    case(enTransactions):
        if (LoggedInUser.Permission & 32)
            RunTransactions(File, vClients);
        else
            DenyAccessScreen();
        return true;
    case(enManageUsers):
        if (LoggedInUser.Permission & 64)
            RunManageUsers(UsersFile, sUsers);
        else
            DenyAccessScreen();
        return true;
    case(enLogOut):
        return false;
    default:
        cout << "Invalid choice!";
        PauseScreen();
        return true;
    }

}
void RunMainScreen() {

    system("cls");
    cout << "=======================================================" << endl;
    cout << "\t\t  Main Menue Screen" << endl;
    cout << "=======================================================" << endl;
    cout << endl << "\t\t[1] Show Client List." << endl
        << "\t\t[2] Add New Client." << endl
        << "\t\t[3] Delete Client." << endl
        << "\t\t[4] Update Client Info." << endl
        << "\t\t[5] Find Client." << endl
        << "\t\t[6] Transactions." << endl
        << "\t\t[7] Manage Users." << endl
        << "\t\t[8] LogOut.\n" << endl;
    cout << "=======================================================" << endl;
    cout << "Choose What Do You Want To Do [1] to [8] ? ";
}
void RunMain(sFileInfo ClientsFile, sFileInfo UsersFile, sUser LoggedInUser, vector <sUser>& vAllUsers) {

    vector <sClient> vAllClients = GetAllClientsRecordsFromFile(ClientsFile);
    while (true) {
        RunMainScreen();
        if (!RunMainProgram(ClientsFile, UsersFile, vAllClients, LoggedInUser, vAllUsers))
            break;
    }
}
//Main Use-Main Use-Main Use

//Main Use-Main Use-Main Use
void RunLoginScreen(bool FailedLoginTrigger) {


    system("cls");
    cout << "=======================================================" << endl;
    cout << "\t\t    Login Screen" << endl;
    cout << "=======================================================" << endl;
    if (FailedLoginTrigger)
        cout << "Invalid Username/Password" << endl;

}
void RunLogin(sFileInfo UsersFileInfo, sFileInfo ClientsFileInfo) {
    bool FailedLoginTrigger = false;
    vector <sUser> vAllUsers = GetAllUsersRecordsFromFile(UsersFileInfo);
    while (true) {
        RunLoginScreen(FailedLoginTrigger);
        sUser User = ReadUsernameAndPassword();

        if (SearchUserByUsernameAndPassword(vAllUsers, User)) {
            RunMain(ClientsFileInfo, UsersFileInfo, User, vAllUsers);
            FailedLoginTrigger = false;
        }
        else
            FailedLoginTrigger = true;
    }

}
void RunProgram() {
    sFileInfo UsersFileInfo;
    UsersFileInfo.Link = "Data/UsersData.txt";
    UsersFileInfo.Seperator = "?<>?";
    sFileInfo ClientsFileInfo;
    ClientsFileInfo.Link = "Data/ClientsData.txt";
    ClientsFileInfo.Seperator = "#//#";

    RunLogin(UsersFileInfo, ClientsFileInfo);
}
//Main Use-Main Use-Main Use

int main() {

    RunProgram();

}