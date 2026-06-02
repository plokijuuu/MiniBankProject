#include "MainWindow.h"
#include "ui_MainWindow.h"

#include <QDoubleValidator>
#include <QIntValidator>
#include <QLocale>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    ui->accountIdInput->setValidator(new QIntValidator(1, 999999999, ui->accountIdInput));

    auto *amountValidator = new QDoubleValidator(0.01, 1000000000.0, 2, ui->amountInput);
    amountValidator->setNotation(QDoubleValidator::StandardNotation);
    amountValidator->setLocale(QLocale::C);
    ui->amountInput->setValidator(amountValidator);

    ui->stackedWidget->setCurrentWidget(ui->welcomePage);

    connect(ui->createAccountButton, &QPushButton::clicked, this, &MainWindow::createAccount);
    connect(ui->loginButton, &QPushButton::clicked, this, &MainWindow::login);
    connect(ui->accountIdInput, &QLineEdit::returnPressed, this, &MainWindow::login);

    connect(ui->depositButton, &QPushButton::clicked, this, &MainWindow::deposit);
    connect(ui->withdrawButton, &QPushButton::clicked, this, &MainWindow::withdraw);
    connect(ui->logoutButton, &QPushButton::clicked, this, &MainWindow::logout);
    connect(ui->amountInput, &QLineEdit::returnPressed, this, &MainWindow::deposit);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::createAccount() {
    const QString name = ui->nameInput->text().trimmed();
    const QString surname = ui->surnameInput->text().trimmed();

    if (name.isEmpty() || surname.isEmpty()) {
        QMessageBox::warning(this, "Invalid data", "Enter your first name and last name.");
        return;
    }

    Account *newAccount = bank.addAccount(name.toStdString(), surname.toStdString());

    if (!newAccount) {
        QMessageBox::critical(this, "Error", "Could not create the account.");
        return;
    }

    QMessageBox::information(this,"Account created",
            "Your account has been established.\n\nAccount's number: "
            + QString::number(newAccount->getId())
            + "\n\nPlease use this number to log in."
    );

    ui->nameInput->clear();
    ui->surnameInput->clear();
}

void MainWindow::login() {
    bool ok = false;
    const int id = ui->accountIdInput->text().toInt(&ok);

    if (!ok) {
        QMessageBox::warning(this, "Invalid data", "Enter a valid account ID.");
        return;
    }

    Account *account = bank.logIn(id);

    if (!account) {
        QMessageBox::warning(this, "Login failed", "Account has not been found with ID: " + QString::number(id));
        return;
    }

    currentAccount = account;
    updateAccountView();
    clearWelcomeInputs();
    ui->stackedWidget->setCurrentWidget(ui->bankPage);
}

void MainWindow::deposit() {
    if (!currentAccount) {
        return;
    }

    bool ok = false;
    const double amount = readAmount(ok);

    if (!ok || amount <= 0.0) {
        QMessageBox::warning(this, "Invalid amount", "Enter an amount greater than 0.");
        return;
    }

    if (!currentAccount->deposit(amount)) {
        QMessageBox::warning(this, "Deposit error", "Invalid amount.");
        return;
    }

    ui->amountInput->clear();
    updateAccountView();
}

void MainWindow::withdraw() {
    if (!currentAccount) {
        return;
    }

    bool ok = false;
    const double amount = readAmount(ok);

    if (!ok || amount <= 0.0) {
        QMessageBox::warning(this, "Invalid amount", "Enter an amount greater than 0.");
        return;
    }

    if (!currentAccount->withdraw(amount)) {
        QMessageBox::warning(this, "Withdraw error", "Not enough money or invalid amount.");
        return;
    }

    ui->amountInput->clear();
    updateAccountView();
}

void MainWindow::logout() {
    currentAccount = nullptr;
    ui->amountInput->clear();
    ui->stackedWidget->setCurrentWidget(ui->welcomePage);
}

void MainWindow::updateAccountView() {
    if (!currentAccount) {
        return;
    }

    ui->loggedUserLabel->setText(
        QString::fromStdString(currentAccount->getName()) + " "
        + QString::fromStdString(currentAccount->getSurname())
    );

    ui->accountIdLabel->setText(QString::number(currentAccount->getId()));
    ui->balanceLabel->setText(QString::number(currentAccount->getBalance(), 'f', 2) + " PLN");
}

void MainWindow::clearWelcomeInputs() {
    ui->nameInput->clear();
    ui->surnameInput->clear();
    ui->accountIdInput->clear();
}

double MainWindow::readAmount(bool &ok) const {
    QString text = ui->amountInput->text().trimmed();
    text.replace(',', '.');
    return text.toDouble(&ok);
}
