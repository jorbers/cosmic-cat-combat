#include "signupwindow.h"
#include <QtCore/qdatetime.h>

SignUpWindow::SignUpWindow(QWidget *parent)
    : QWidget(parent), ui(new Ui::SignUpWindow),
    selectedAvatar(":/catpics/maxwell.jpg"){
    ui->setupUi(this);

    // connect signup and main menu btn
    connect(ui->signup_button, &QPushButton::clicked, this, &SignUpWindow::on_signup_clicked);
    connect(ui->main_menu_button,&QPushButton::clicked, this, &SignUpWindow::on_menu_clicked);

    //possibly add later:
    //1.)since they are all in a groupbox use "set exclusive" to highlight only one selected avatar?
    //2.)clear all for convience

    //avatar aka icons/profile pics
    connect(ui->panic_icon,        &QPushButton::clicked, this, [this]{ selectedAvatar = ":/catpics/panic_cat.jpeg"; });
    connect(ui->angy_icon,         &QPushButton::clicked, this, [this]{ selectedAvatar = ":/catpics/angy_cat.jpg"; });
    connect(ui->csi_icon,          &QPushButton::clicked, this, [this]{ selectedAvatar = ":/catpics/csi_cat.jpeg"; });
    connect(ui->dinner_icon,       &QPushButton::clicked, this, [this]{ selectedAvatar = ":/catpics/dinner_cat.jpg"; });
    connect(ui->huh_icon,          &QPushButton::clicked, this, [this]{ selectedAvatar = ":/catpics/huh_cat.jpg.jpeg"; });
    connect(ui->lil_bean_icon,     &QPushButton::clicked, this, [this]{ selectedAvatar = ":/catpics/lil_bean_cat.jpeg"; });
    connect(ui->you_got_game_icon, &QPushButton::clicked, this, [this]{ selectedAvatar = ":/catpics/u_got_games_cat.jpg"; });
    connect(ui->im_fine_icon,      &QPushButton::clicked, this, [this]{ selectedAvatar = ":/catpics/im_fine_cat.jpg.jpeg"; });
    connect(ui->maxwell_icon,      &QPushButton::clicked, this, [this]{ selectedAvatar = ":/catpics/maxwell.jpg"; });
    connect(ui->man_icon,          &QPushButton::clicked, this, [this]{ selectedAvatar = ":/catpics/man_cat.jpg"; });
}

SignUpWindow::~SignUpWindow(){
    delete ui;
}

//clicked buttons
void SignUpWindow::on_menu_clicked(){
    emit main_menu_return();
}

void SignUpWindow::on_signup_clicked(){
    sign_up_request();
}

//functions
bool SignUpWindow::check_unique_username(QString &username){ //in player manager
    if (PlayerManager::getInstance()->usernameTaken(username)) {
        ui->popup_login_msg->setText("Username already taken.");
        return false;
    }
    return true;
}

bool SignUpWindow::check_valid_password(QString & password1, QString & password2){//static? both login and signup need to verify
    if (password1 != password2){
        ui->popup_login_msg->setText("Passwords do not match.");
        return false;
    }

    if (password1.length() < 8){
        ui->popup_login_msg->setText("Password must be at least 8 characters.");
        return false;
    }

    bool has_num = false;
    bool has_upper_case = false;
    bool has_lower_case = false;

    for(QChar &c : password1){
        if (c.isDigit()){
            has_num = true;
        }
        else if (c.isUpper()){
            has_upper_case = true;
        }
        else if (c.isLower()){
            has_lower_case = true;
        }

        if (has_num && has_upper_case && has_lower_case)
            return true;  // early exit if all conditions are met
    }
    ui->popup_login_msg->setText("Use at least one digit, uppercase & lowercase letter.");
    return false;
}





void SignUpWindow::sign_up_request(){

    //get data
    QString first_name = ui->first_name_edit->text();
    QString last_name = ui->last_name_edit->text();
    int age = ui->age_spin_box->value();
    QDate birthday = ui->dateEdit->date();
    QString username = ui->username_edit->text();
    QString password1 = ui->password1_edit->text();
    QString password2 = ui->password2_edit->text();

    //check if any fields are empty
    QString missingField;
    if (first_name.isEmpty()) {
        missingField = "First Name";
    }
    else if (last_name.isEmpty()) {
        missingField = "Last Name";
    }
    else if(age <= 0){
        missingField = "Age";
    }
    else if (birthday == QDate(1800,01,02)){
        missingField = "Date of Birth";
    }
    else if (username.isEmpty()) {
        missingField = "Username";
    }
    else if (password1.isEmpty() || password2.isEmpty()) {
        missingField = "Password";
    }

    if (!missingField.isEmpty()) {
        ui->popup_login_msg->setText("Please fill in: " + missingField);
        return;
    }

    if (!check_unique_username(username)) {
        return;
    }

    //check passwords
    if(!check_valid_password(password1, password2)){
        return;
    }

    //make new player
    QJsonObject json;
    json["username"] = username;
    json["password"] = password1;
    json["firstName"] = first_name;
    json["lastName"] = last_name;
    json["age"] = age;
    json["birthday"] = birthday.toString("yyyy-MM-dd");
    json["avatar"] = selectedAvatar;

    Player new_player(json);
    PlayerManager *pm = PlayerManager::getInstance();
    pm->addPlayer(new_player);
    Player * created_player = pm->getPlayerByUsername(username); //have to get it from global vector
    pm->setCurrentPlayer(created_player);


    // success
    ui->popup_login_msg->setText("Welcome, " + first_name + "!");
    emit valid_signup();
    hide();
}
