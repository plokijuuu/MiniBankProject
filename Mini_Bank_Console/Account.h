#ifndef MINIBANK_ACCOUNT_H
#define MINIBANK_ACCOUNT_H
#include <string>

class Account {
private:
    std::string name;
    std::string surname;
    int id;
    double balance;
public:
    Account(std::string name, std::string surname, int id);

    int getId() const;
    double getBalance() const;
    std::string getName() const;
    std::string getSurname() const;
    bool deposit(double amount);
    bool withdraw(double amount);
    void displayInfo() const;

};


#endif //MINIBANK_ACCOUNT_H