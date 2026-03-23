#include "db.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QDebug>

bool db::connect() {
    QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");

    db.setHostName("localhost");
    db.setPort(5432);
    db.setDatabaseName("search_engine");
    db.setUserName("postgres"); // KAK TUT??
    db.setPassword("postgres"); // ESLI USER POSTGRES TO KAKOY PAROL??

    if (!db.open()) {
        qDebug() << "DB ERROR:" << db.lastError().text();
        return false;
    }

    qDebug() << "DB connected!";
    return true;

}

