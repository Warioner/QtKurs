#include "addkult.h"
#include "QFile"
#include "global.h"
#include "ui_addkult.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>

addKult::addKult(QWidget *parent) : QDialog(parent), ui(new Ui::addKult) {
    ui->setupUi(this);
    connect(ui->pushButton, &QPushButton::clicked, this, &addKult::exits);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &addKult::addNewKult);
}

addKult::~addKult() { delete ui; }

void addKult::exits() {
    emit exKult();
    return;
}

void addKult::addNewKult() {

    if (ui->textEdit->toPlainText().isEmpty()) {
        QMessageBox::critical(this, "Ошибка", "Отсутствует название культуры.");
        return;
    }

    QJsonObject root = getRoot();
    QJsonObject cultures = getData(cellRootJson[0]);

    fileWrite.open(QIODevice::WriteOnly | QIODevice::Truncate);
    QJsonObject newKult = QJsonObject();


    newKult["Начало Посадки"] = ui->dateEdit->date().toString("dd.MM");
    newKult["Конец Посадки"] = ui->dateEdit_2->date().toString("dd.MM");

    newKult["Начало Полив"] = ui->dateEdit_3->date().toString("dd.MM");
    newKult["Конец Полив"] = ui->dateEdit_4->date().toString("dd.MM");

    newKult["Начало Удобрение"] = ui->dateEdit_5->date().toString("dd.MM");
    newKult["Конец Удобрение"] = ui->dateEdit_6->date().toString("dd.MM");

    newKult["Начало Обрезка"] = ui->dateEdit_7->date().toString("dd.MM");
    newKult["Конец Обрезка"] = ui->dateEdit_8->date().toString("dd.MM");

    newKult["Начало Сбор"] = ui->dateEdit_9->date().toString("dd.MM");
    newKult["Конец Сбор"] = ui->dateEdit_10->date().toString("dd.MM");

    newKult["Примечание"] = ui->textEdit_2->toPlainText();

    cultures[ui->textEdit->toPlainText()] = newKult;
    cultures.keys().sort();
    root[cellRootJson[1]] = cultures;
    root.keys().sort();
    fileWrite.write(QJsonDocument(root).toJson());
    fileWrite.close();
}
