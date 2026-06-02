#include "Bank.h"

#include <iostream>

Account* Bank::addAccount(std::string name, std::string surname) {
    Account newAccount(name,surname,firstId);
    accounts.push_back(newAccount);
    firstId++;

    return &accounts.back();
}

Account* Bank::logIn(int id)
{
    for (auto& account : accounts) {
        if (account.getId() == id) {
            return &account;
        }
    }

    return nullptr;
}
