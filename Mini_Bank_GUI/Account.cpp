#include "Account.h"

#include <iostream>
#include <ostream>

Account::Account(std::string nam, std::string sur, int number) {
    this->name = nam;
    this->surname = sur;
    this->id = number;
    this->balance = 0;
}

int Account::getId() const {
    return this->id;
}

std::string Account::getName() const {
    return this->name;
}

std::string Account::getSurname() const {
    return this->surname;
}

double Account::getBalance() const {
    return this->balance;
}

bool Account::deposit(double amount) {
    if (amount <= 0) return false;

    this->balance += amount;
    return true;
}

bool Account::withdraw(double amount) {
    if (amount <= 0 || amount > this->balance) return false;

    this->balance -= amount;
    return true;
}

void Account::displayInfo() const {
    std::cout << "YOUR ACCOUNT'S INFO\n" << std::endl;
    std::cout << "Account number: " << this->getId() << std::endl;
    std::cout << "Name: "<< this->getName() <<std::endl;
    std::cout << "Surname: " << this->getSurname() << std::endl;
    std::cout << "Balance: " << this->getBalance() << std::endl;
}