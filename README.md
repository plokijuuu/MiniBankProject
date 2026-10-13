# MiniBank - C++ Banking Application

MiniBank is a desktop banking application developed using *C++ and the Qt framework*. The project demonstrates object-oriented programming, GUI development, and basic banking operations.

## Features

- *Account Creation* - Create a new account with a unique account ID.
- *Account Login* - Access an existing account using its ID.
- *Deposits* - Add funds to an account.
- *Withdrawals* - Withdraw funds with balance validation.
- *Balance Management* - View the current account balance.
- *Input Validation* - Prevent invalid amounts and display error messages.

## Technologies

- *C++* - Application logic and object-oriented programming
- *Qt Widgets* - Graphical user interface
- *Qt Designer* - UI layout and design
- *STL* - Account management using std::vector

## Application Structure

The application separates banking logic from the graphical user interface.

- Account - Stores account information and handles deposits and withdrawals.
- Bank - Manages accounts, generates account IDs, and provides account lookup.
- MainWindow - Handles user interaction, input validation, and GUI navigation.

## How It Works

1. Create an account by entering your first and last name.
2. Save the generated account ID.
3. Log in using the account ID.
4. Deposit or withdraw funds.
5. View your updated account balance.

## Project Scope

This is an educational project designed to practice C++, object-oriented programming, and desktop GUI development.

Account data is currently stored in memory and is not preserved after closing the application.
