#include <iostream>
#include <QCoreApplication>

#include "db.h"
#include "config.h"
#include "fileprocessor.h"

using namespace std;

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    if (!db::connect()) {
        return -1;
    }

    Config config = loadConfig();

    processFiles(config);

    return 0;
}
