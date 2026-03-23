#ifndef DB_UTILS_H
#define DB_UTILS_H

#include <QString>
#include <QMap>

int getOrCreateDocument(const QString& path);
int getOrCreateWord(const QString& word);
void saveFrequencies(int documentId, const QMap<QString, int>& freq);

#endif // DB_UTILS_H
