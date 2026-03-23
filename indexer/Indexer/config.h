#ifndef CONFIG_H
#define CONFIG_H

#include <QStringList>

struct Config
{
public:
    QStringList paths;
    QStringList extensions;
};

Config loadConfig();

#endif // CONFIG_H
