#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class BankAccount
{
private:
    int accNo;
    char name[50];
    double balance;

public:
    void createAccount()
    {
        cout << "\nEnter Account Number: ";
        cin >> accNo;
        cout << "Enter Customer Name: ";
        cin.ignore();
        cin.getline(name, 50);
        cout << "Enter Initial Deposit: ";
        cin >> balance;
    }

    void showAccount() const
    {
        cout << "\nAccount Number : " << accNo;
        cout << "\nCustomer Name  : " << name;
        cout << "\nBalance        : " << balance << endl;
    }

    int getAccNo() const
    {
        return accNo;
    }

    double getBalance() const
    {
        return balance;
    }

    void deposit(double amount)
    {
        balance += amount;
    }

    bool withdraw(double amount)
    {
        if (amount > balance)
        {
            return false;
        }
        balance -= amount;
        return true;
    }
};

// Create Account
void createNewAccount()
{
    BankAccount acc;
    ofstream file("bank.dat", ios::binary | ios::app);

    acc.createAccount();
    file.write((char *)&acc, sizeof(acc));

    file.close();
    cout << "\nAccount Created Successfully!\n";
}

// Display All Accounts
void displayAllAccounts()
{
    BankAccount acc;
    ifstream file("bank.dat", ios::binary);

    cout << "\n===== All Accounts =====\n";

    while (file.read((char *)&acc, sizeof(acc)))
    {
        acc.showAccount();
        cout << "------------------------";
    }

    file.close();
}

// Search Account
void searchAccount()
{
    int no;
    bool found = false;
    BankAccount acc;

    cout << "\nEnter Account Number: ";
    cin >> no;

    ifstream file("bank.dat", ios::binary);

    while (file.read((char *)&acc, sizeof(acc)))
    {
        if (acc.getAccNo() == no)
        {
            cout << "\nAccount Found:\n";
            acc.showAccount();
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nAccount Not Found!\n";
}

// Deposit
void depositMoney()
{
    int no;
    double amt;
    bool found = false;
    BankAccount acc;

    cout << "\nEnter Account Number: ";
    cin >> no;
    cout << "Enter Amount to Deposit: ";
    cin >> amt;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    while (file.read((char *)&acc, sizeof(acc)))
    {
        if (acc.getAccNo() == no)
        {
            acc.deposit(amt);

            file.seekp(-static_cast<streamoff>(sizeof(acc)), ios::cur);
            file.write((char *)&acc, sizeof(acc));

            cout << "\nDeposit Successful!\n";
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nAccount Not Found!\n";
}

// Withdraw
void withdrawMoney()
{
    int no;
    double amt;
    bool found = false;
    BankAccount acc;

    cout << "\nEnter Account Number: ";
    cin >> no;
    cout << "Enter Amount to Withdraw: ";
    cin >> amt;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    while (file.read((char *)&acc, sizeof(acc)))
    {
        if (acc.getAccNo() == no)
        {
            if (acc.withdraw(amt))
            {
                file.seekp(-static_cast<streamoff>(sizeof(acc)), ios::cur);
                file.write((char *)&acc, sizeof(acc));
                cout << "\nWithdrawal Successful!\n";
            }
            else
            {
                cout << "\nInsufficient Balance!\n";
            }

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nAccount Not Found!\n";
}

// Balance Check
void checkBalance()
{
    int no;
    bool found = false;
    BankAccount acc;

    cout << "\nEnter Account Number: ";
    cin >> no;

    ifstream file("bank.dat", ios::binary);

    while (file.read((char *)&acc, sizeof(acc)))
    {
        if (acc.getAccNo() == no)
        {
            cout << "\nCurrent Balance: " << acc.getBalance() << endl;
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nAccount Not Found!\n";
}

// Main Menu
int main()
{
    int choice;

    do
    {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";
        cout << "1. Create New Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Search Account\n";
        cout << "6. Display All Accounts\n";
        cout << "7. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            createNewAccount();
            break;
        case 2:
            depositMoney();
            break;
        case 3:
            withdrawMoney();
            break;
        case 4:
            checkBalance();
            break;
        case 5:
            searchAccount();
            break;
        case 6:
            displayAllAccounts();
            break;
        case 7:
            cout << "\nThank You!\n";
            break;
        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}