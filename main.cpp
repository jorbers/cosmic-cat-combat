#include <QApplication>
#include "forms.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    forms *mainForm = new forms();
    mainForm->show();

    return a.exec();
}
