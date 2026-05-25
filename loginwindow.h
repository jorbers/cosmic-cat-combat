#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QWidget>

namespace Ui {
class LoginWindow;
}

class LoginWindow: public QWidget
{
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);

signals:
    void main_menu_return();
    void login_success();

private:
    Ui::LoginWindow* ui;
    void attemptLogin();
};
#endif // LOGINWINDOW_H
