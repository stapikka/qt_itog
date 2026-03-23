#include "mainwindow.h"
#include "db.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    if(!db::connect()) {
        return -1;
    }

    MainWindow w;
    w.show();
    return a.exec();
}
