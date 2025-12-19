#include "logins.h"
#include "global.h"
#include "mainwindow.h"
#include "ui_logins.h"
#include <QMessageBox>

logins::logins(QWidget *parent) : QDialog(parent), ui(new Ui::logins) {

    ui->setupUi(this);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &logins::login);
    connect(ui->pushButton, &QPushButton::clicked, this, &logins::closes);
}

logins::~logins() { delete ui; }

void logins::login() {

    MainWindow *w = new MainWindow;
    userName = ui->textEdit->toPlainText().trimmed();
    if (userName.isEmpty() || userName == "users") {
        QMessageBox::critical(this, "Ошибка",
                              "Имя пользователя не должно быть пустим.");
        return;
    }

    QString fileName =  "users.json";
    QFile file(fileName);
    // Проверяем существование
    if (file.exists()) {
        qDebug() << "Файл уже существует";
    } else {
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            qDebug() << "Файл создан успешно";
        } else {
            qDebug() << "Ошибка создания файла:" << file.errorString();
        }
    }

    file.open(QIODevice::ReadOnly);

    QByteArray data = file.readAll();
    file.close();
    QJsonDocument doc = QJsonDocument::fromJson(data);

    QJsonObject users = doc.object();

    if(users.contains(userName))
    {
        QString password = ui->textEdit_2->toPlainText();
        QByteArray passwordData = password.toUtf8();
        QByteArray hash = QCryptographicHash::hash(passwordData, QCryptographicHash::Sha256);
        QString hashPassword = QString(hash.toHex());

        QString userPassword = users[userName].toObject()["password"].toString();

        qDebug() << hashPassword;
        qDebug() << userPassword;

        if(hashPassword != userPassword)
        {
            QMessageBox::critical(this, "Ошибка",
                                  "Неверный пароль.");
            return;
        }
    }
    else
    {

        QString nameFile = userName + "users.json";

        file.open(QIODevice::ReadOnly);

        QByteArray data = file.readAll();
        file.close();
        QJsonDocument doc = QJsonDocument::fromJson(data);

        QJsonObject root = doc.object();



        QJsonObject newUser = QJsonObject();
        QString password = ui->textEdit_2->toPlainText();
        QByteArray passwordData = password.toUtf8();
        QByteArray hash = QCryptographicHash::hash(passwordData, QCryptographicHash::Sha256);

        newUser["password"] = QString(hash.toHex());

        root[userName] = newUser;


        file.open(QIODevice::WriteOnly | QIODevice::Truncate);
        file.write(QJsonDocument(root).toJson());
        file.close();
    }


    w->initFile();
    w->show();
    this->close();
    return;
}

void logins::closes() {
    this->close();
    return;
}
