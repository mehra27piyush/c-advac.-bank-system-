#include<iostream>
#include<fstream>
#include<cstring>
using namespace std;

class BankAccount
{
private:
    int accNo;
    char name[50];
    int pin;
    float balance;
    int transactions;

public:
    void createAccount();
    void showAccount();
    void deposit();
    void withdraw();
    bool matchAcc(int);
    bool checkPIN(int);
};

void BankAccount::createAccount()
{
    cout << "\nEnter Account Number: ";
    cin >> accNo;

    cout << "Enter Name: ";
    cin.ignore();
    cin.getline(name, 50);

    cout << "Set 4 Digit PIN: ";
    cin >> pin;

    cout << "Enter Initial Balance (Minimum 500): ";
    cin >> balance;

    if(balance < 500)
    {
        balance = 500;
        cout << "Minimum balance set to 500.\n";
    }

    transactions = 0;

    cout << "\nAccount Created Successfully!\n";
}

void BankAccount::showAccount()
{
    cout << "\nAccount Number: " << accNo;
    cout << "\nName: " << name;
    cout << "\nBalance: " << balance;
    cout << "\nTotal Transactions: " << transactions << endl;
}

void BankAccount::deposit()
{
    float amt;
    cout << "Enter amount to deposit: ";
    cin >> amt;

    if(amt > 0)
    {
        balance += amt;
        transactions++;
        cout << "Deposit Successful!\n";
    }
    else
        cout << "Invalid Amount!\n";
}

void BankAccount::withdraw()
{
    float amt;
    cout << "Enter amount to withdraw: ";
    cin >> amt;

    if(amt <= balance && (balance - amt) >= 500)
    {
        balance -= amt;
        transactions++;
        cout << "Withdrawal Successful!\n";
    }
    else
        cout << "Insufficient Balance (Minimum 500 required)!\n";
}

bool BankAccount::matchAcc(int num)
{
    return (accNo == num);
}

bool BankAccount::checkPIN(int p)
{
    return (pin == p);
}

int main()
{
    BankAccount obj;
    fstream file;
    int choice, accNo, userPin;
    bool found;

    do
    {
        cout << "\n====== ADVANCED BANK SYSTEM ======";
        cout << "\n1. Create Account";
        cout << "\n2. View Account";
        cout << "\n3. Deposit";
        cout << "\n4. Withdraw";
        cout << "\n5. View All Accounts";
        cout << "\n6. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch(choice)
        {
        case 1:
            file.open("bank.dat", ios::binary | ios::app);
            obj.createAccount();
            file.write((char*)&obj, sizeof(obj));
            file.close();
            break;

        case 2:
            cout << "Enter Account Number: ";
            cin >> accNo;
            cout << "Enter PIN: ";
            cin >> userPin;

            file.open("bank.dat", ios::binary | ios::in);
            found = false;

            while(file.read((char*)&obj, sizeof(obj)))
            {
                if(obj.matchAcc(accNo) && obj.checkPIN(userPin))
                {
                    obj.showAccount();
                    found = true;
                }
            }

            file.close();
            if(!found)
                cout << "Account Not Found or Wrong PIN!\n";
            break;

        case 3:
            cout << "Enter Account Number: ";
            cin >> accNo;
            cout << "Enter PIN: ";
            cin >> userPin;

            file.open("bank.dat", ios::binary | ios::in | ios::out);
            found = false;

            while(file.read((char*)&obj, sizeof(obj)))
            {
                if(obj.matchAcc(accNo) && obj.checkPIN(userPin))
                {
                    obj.deposit();
                    int pos = -1 * sizeof(obj);
                    file.seekp(pos, ios::cur);
                    file.write((char*)&obj, sizeof(obj));
                    found = true;
                }
            }

            file.close();
            if(!found)
                cout << "Account Not Found or Wrong PIN!\n";
            break;

        case 4:
            cout << "Enter Account Number: ";
            cin >> accNo;
            cout << "Enter PIN: ";
            cin >> userPin;

            file.open("bank.dat", ios::binary | ios::in | ios::out);
            found = false;

            while(file.read((char*)&obj, sizeof(obj)))
            {
                if(obj.matchAcc(accNo) && obj.checkPIN(userPin))
                {
                    obj.withdraw();
                    int pos = -1 * sizeof(obj);
                    file.seekp(pos, ios::cur);
                    file.write((char*)&obj, sizeof(obj));
                    found = true;
                }
            }

            file.close();
            if(!found)
                cout << "Account Not Found or Wrong PIN!\n";
            break;

        case 5:
            file.open("bank.dat", ios::binary | ios::in);
            while(file.read((char*)&obj, sizeof(obj)))
            {
                obj.showAccount();
                cout << "\n-------------------";
            }
            file.close();
            break;

        case 6:
            cout << "Thank You!\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while(choice != 6);

    return 0;
}