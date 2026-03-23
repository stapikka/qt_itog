#include "textprocessor.h"

#include <QFile>
#include <QRegularExpression>
#include <QDebug>

QMap<QString, int> processText(const QString& filePath) {
    QMap<QString, int> freq;

    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Failed to open file:" << filePath;
        return freq;
    }

    QString text = file.readAll();

    //приведение к нижнему регистру
    text = text.toLower();

    //удаление всего кроме букв/цифр/пробелов
    text.replace(QRegularExpression("[^a-zA-Zа-яА-Я0-9 ]"), " ");

    //разбиваем на слова
    QStringList words = text.split(" ", Qt::SkipEmptyParts);

    for (const QString& word : words) {
        if (word.length() < 3 || word.length() > 32)
            continue;

        freq[word]++;
    }

    return freq;
}
