#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QSqlQuery>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    loadWords();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pb_find_clicked()
{
    QString queryText = ui->le_search->text().toLower();

    QStringList words = queryText.split(" ", Qt::SkipEmptyParts);

    if(words.isEmpty()) {
        ui->te_result->setText("Введите запрос");
        return;
    }

    if (words.size() > 4)
        words = words.mid(0, 4);

    QStringList quotedWords;
    for (const QString& word : words) {
        quotedWords << "'" + word + "'";
    }

    QString inClause = quotedWords.join(",");

    QString sql = QString(R"(
        SELECT d.path, SUM(dw.frequency) as relevance
        FROM documents d
        JOIN document_words dw ON d.id = dw.document_id
        JOIN words w ON w.id = dw.word_id
        WHERE w.word IN (%1)
        GROUP BY d.id
        HAVING COUNT(DISTINCT w.word) = %2
        ORDER BY relevance DESC
        LIMIT 10
    )").arg(inClause).arg(words.size());

    QSqlQuery query;

    if(!query.exec(sql)) {
        ui->te_result->setText("Ошибка запроса");
        // qDebug() << query.lastError();
        return;
    }

    QString result;

    while(query.next()) {
        QString path = query.value(0).toString();
        int relevance = query.value(1).toInt();

        result += path + " (релевантность: " + QString::number(relevance) + ")\n";
    }

    if(result.isEmpty()) {
        result = "Ничего не найдено";
    }

    ui->te_result->setText(result);
}

void MainWindow::loadWords() {
    QSqlQuery query;

    QString sql = R"(
        SELECT w.word, SUM(dw.frequency) as total
        FROM words w
        JOIN document_words dw ON w.id = dw.word_id
        GROUP BY w.word
        ORDER BY total DESC
    )";

    if (!query.exec(sql)) {
        // qDebug() << "Words query error:" << query.lastError();
        return;
    }

    ui->tw_wordstable->setRowCount(0);
    ui->tw_wordstable->setRowCount(2);
    ui->tw_wordstable->setHorizontalHeaderLabels({"Слово", "Частота"});
    ui->tw_wordstable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    int row = 0;

    while(query.next()) {
        ui->tw_wordstable->insertRow(row);

        ui->tw_wordstable->setItem(row, 0,
                                   new QTableWidgetItem(query.value(0).toString()));

        ui->tw_wordstable->setItem(row, 1,
                                   new QTableWidgetItem(QString::number(query.value(1).toInt())));

        row++;
    }
}

