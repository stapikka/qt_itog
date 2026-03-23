#include "config.h"
#include <QSettings>
#include <QDebug>
#include <QCoreApplication>
#include <QFile>

Config loadConfig() {
    Config config;

    QString configPath = QCoreApplication::applicationDirPath() + "/config.ini";

    qDebug() << "Config path:" << configPath;
    qDebug() << "File exists:" << QFile::exists(configPath);

    QSettings settings(configPath, QSettings::IniFormat);
    // QSettings settings("config.ini", QSettings::IniFormat);

    QVariant pathsValue = settings.value("Indexer/paths");

    if (pathsValue.typeName() == QString("QStringList")) {
        config.paths = pathsValue.toStringList();
    } else {
        config.paths = pathsValue.toString().split(",", Qt::SkipEmptyParts);
    }

    for (QString& path : config.paths)
        path = path.trimmed();

    QVariant extValue = settings.value("Indexer/extensions");

    if (extValue.typeName() == QString("QStringList")) {
        config.extensions = extValue.toStringList();
    } else {
        config.extensions = extValue.toString().split(",", Qt::SkipEmptyParts);
    }

    for (QString& ext : config.extensions)
        ext = ext.trimmed();

    qDebug() << "Paths:" << config.paths;
    qDebug() << "Extensions:" << config.extensions;

    return config;
}

