#include <iostream>

#include "Bank.h"

using namespace std;
// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
int main() {
    Bank bank;
    int input = 7;

    do {
        cout << "Welcome to MiniBank!" << endl << endl;
        cout << "Please choose the number:" << endl;
        cout << "1. Create Account" << endl;
        cout << "2. Login" << endl;
        cout << "0. Exit" << endl;
        cin >> input;

        string name, surname;

        switch (input) {
            case 1: {
                cout << "Please enter your name: ";
                cin >> name;
                cout << "Please enter your surname: ";
                cin >> surname;

                Account* newAccount = bank.addAccount(name,surname);

                cout << "Your account has been established" << endl;
                cout << "Your account's number: " << newAccount->getId() << endl;
                cout << "Please use this number to log in" << endl;
                break;
            }
            case 2: {
                int id;
                cout << "Enter account number: ";
                cin >> id;
                Account* account = bank.logIn(id);

                if (!account) {
                    cout << "Account "<< id << " has not been found" << endl;
                    break;
                }

                int input2 = 7;

                do {
                    cout << "Please choose the number:" << endl;
                    cout << "1. Deposit" << endl;
                    cout << "2. Withdraw" << endl;
                    cout << "3. Display info" << endl;
                    cout << "0. Log out" << endl;
                    cin >> input2;

                    double money;

                    switch (input2) {
                        case 1:
                            cout << "Please enter an amount to deposit:";
                            cin >> money;

                            if (account->deposit(money)) {
                                cout << "Deposited " << money << " to " << account->getId() << "account" << endl;
                            }
                            else cout << "Deposit error. Invalid amount" << endl;

                            break;
                        case 2:
                            cout << "Please enter an amount to withdraw:";
                            cin >> money;

                            if (account->withdraw(money))
                                cout << "Withdrew " << money << " from " << account->getId() << "account" << endl;
                            else
                                cout << "Withdraw error. Not enough money or invalid amount" << endl;
                            break;
                        case 3:
                            account->displayInfo();
                            break;
                    }
                }while (input2 != 0);
                break;
            }

        }


    }while (input != 0);
}