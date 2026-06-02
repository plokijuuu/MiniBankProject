#ifndef MINIBANK_BANK_H
#define MINIBANK_BANK_H
#include <vector>

#include "Account.h"

class Bank {
private:
    std::vector<Account> accounts;
    int firstId = 1234;

public:
    Account* addAccount(std::string name, std::string surname);
    Account* logIn(int id);

};


#endif //MINIBANK_BANK_H