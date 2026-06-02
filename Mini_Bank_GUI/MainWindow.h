#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "Bank.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void createAccount();
    void login();
    void deposit();
    void withdraw();
    void logout();

private:
    void updateAccountView();
    void clearWelcomeInputs();
    double readAmount(bool &ok) const;

    Ui::MainWindow *ui;
    Bank bank;
    Account *currentAccount = nullptr;
};

#endif // MAINWINDOW_H
