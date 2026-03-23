#include "fileprocessor.h"
#include "db_utils.h"
#include <QDirIterator>
#include <QDebug>

bool hasValidExtension(const QString& filePath, const QStringList& extensions) {
    for (const QString& ext : extensions) {
        if (filePath.endsWith("." + ext, Qt::CaseInsensitive))
            return true;
    }
    return false;
}

void processFiles(const Config& config) {
    for (const QString& path : config.paths) {

        QDirIterator it(path, QDir::Files, QDirIterator::Subdirectories);

        while (it.hasNext()) {
            QString filePath = it.next();

            if (!hasValidExtension(filePath, config.extensions))
                continue;

            qDebug() << "Processing file:" << filePath;

            QMap<QString, int> freq = processText(filePath);

            // for (auto it = freq.begin(); it != freq.end(); ++it) {
            //     qDebug() << it.key() << ":" << it.value();
            // }

            int docId = getOrCreateDocument(filePath);

            if (docId != -1) {
                saveFrequencies(docId, freq);
            }
        }
    }
}
