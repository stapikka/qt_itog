#include "db_utils.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

int getOrCreateDocument(const QString& path) {
    QSqlQuery query;

    // вставка
    query.prepare(R"(
        INSERT INTO documents(path)
        VALUES(:path)
        ON CONFLICT (path) DO NOTHING
    )");

    query.bindValue(":path", path);

    if (!query.exec()) {
        qDebug() << "Insert document error:" << query.lastError();
    }

    // получение id
    query.prepare("SELECT id FROM documents WHERE path = :path");
    query.bindValue(":path", path);

    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }

    return -1;
}

int getOrCreateWord(const QString& word) {
    QSqlQuery query;

    query.prepare(R"(
        INSERT INTO words(word)
        VALUES(:word)
        ON CONFLICT (word) DO NOTHING
    )");

    query.bindValue(":word", word);

    if (!query.exec()) {
        qDebug() << "Insert word error:" << query.lastError();
    }

    query.prepare("SELECT id FROM words WHERE word = :word");
    query.bindValue(":word", word);

    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }

    return -1;
}

void saveFrequencies(int documentId, const QMap<QString, int>& freq) {
    QSqlQuery query;

    for (auto it = freq.begin(); it != freq.end(); ++it) {
        int wordId = getOrCreateWord(it.key());

        query.prepare(R"(
            INSERT INTO document_words(document_id, word_id, frequency)
            VALUES(:doc, :word, :freq)
            ON CONFLICT (document_id, word_id)
            DO UPDATE SET frequency = EXCLUDED.frequency
        )");

        query.bindValue(":doc", documentId);
        query.bindValue(":word", wordId);
        query.bindValue(":freq", it.value());

        if (!query.exec()) {
            qDebug() << "Insert frequency error:" << query.lastError();
        }
    }
}
