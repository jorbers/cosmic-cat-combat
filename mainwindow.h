
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "ui_mainwindow.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    void setLogin();
    void setSignUp();
    void setGuest();
    void quitGame();

signals:
    void loginClicked();
    void signupClicked();
    void playClicked();
private:
    Ui::MainWindow ui; // gives access to all widgets in mainwindow.ui
};

#endif // MAINWINDOW_H
