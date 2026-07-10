#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>

using namespace std;

class BankAccount
{
private:
    int accountNo;
    char name[50];
    double balance;

public:
    void createAccount()
    {
        cout << "\nEnter Account Number: ";
        cin >> accountNo;

        cin.ignore();

        cout << "Enter Customer Name: ";
        cin.getline(name, 50);

        cout << "Enter Initial Deposit Amount: ";
        cin >> balance;
    }

    void showAccount() const
    {
        cout << "\n--------------------------------";
        cout << "\nAccount Number : " << accountNo;
        cout << "\nCustomer Name  : " << name;
        cout << "\nBalance        : Rs. " << fixed << setprecision(2) << balance;
        cout << "\n--------------------------------\n";
    }

    int getAccountNo() const
    {
        return accountNo;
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

    double getBalance() const
    {
        return balance;
    }
};

void createNewAccount()
{
    BankAccount acc;

    ofstream file("bank.dat", ios::binary | ios::app);

    acc.createAccount();

    file.write(reinterpret_cast<char *>(&acc), sizeof(acc));

    file.close();

    cout << "\nAccount Created Successfully!\n";
}

void displayAccount()
{
    int accNo;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    BankAccount acc;
    ifstream file("bank.dat", ios::binary);

    while (file.read(reinterpret_cast<char *>(&acc), sizeof(acc)))
    {
        if (acc.getAccountNo() == accNo)
        {
            acc.showAccount();
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
    {
        cout << "\nAccount Not Found!\n";
    }
}

void depositMoney()
{
    int accNo;
    double amount;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    cout << "Enter Deposit Amount: ";
    cin >> amount;

    BankAccount acc;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    while (file.read(reinterpret_cast<char *>(&acc), sizeof(acc)))
    {
        if (acc.getAccountNo() == accNo)
        {
            acc.deposit(amount);

            int pos = file.tellg();
            file.seekp(pos - sizeof(acc));

            file.write(reinterpret_cast<char *>(&acc), sizeof(acc));

            cout << "\nAmount Deposited Successfully!\n";

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
    {
        cout << "\nAccount Not Found!\n";
    }
}

void withdrawMoney()
{
    int accNo;
    double amount;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    cout << "Enter Withdrawal Amount: ";
    cin >> amount;

    BankAccount acc;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    while (file.read(reinterpret_cast<char *>(&acc), sizeof(acc)))
    {
        if (acc.getAccountNo() == accNo)
        {
            if (acc.withdraw(amount))
            {
                int pos = file.tellg();
                file.seekp(pos - sizeof(acc));

                file.write(reinterpret_cast<char *>(&acc), sizeof(acc));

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
    {
        cout << "\nAccount Not Found!\n";
    }
}

void checkBalance()
{
    int accNo;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    BankAccount acc;

    ifstream file("bank.dat", ios::binary);

    while (file.read(reinterpret_cast<char *>(&acc), sizeof(acc)))
    {
        if (acc.getAccountNo() == accNo)
        {
            cout << "\nCurrent Balance = Rs. "
                 << fixed << setprecision(2)
                 << acc.getBalance() << endl;

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
    {
        cout << "\nAccount Not Found!\n";
    }
}
int main()
{
    int choice;

    do
    {
        cout << "\n\n========== BANK MANAGEMENT SYSTEM ==========";
        cout << "\n1. Create New Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Balance";
        cout << "\n5. Display Account Details";
        cout << "\n6. Exit";

        cout << "\n\nEnter Your Choice: ";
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
            displayAccount();
            break;

        case 6:
            cout << "\nThank You for Using the System!\n";
            break;

        default:
            cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 6);

    return 0;
}