#include "global.h"

QString userName = "";
QString filterKult = "";
QString filterSeason = "";
QString filterWork = "";
std::vector<job> listJobs;

QFile fileRead;
QFile fileWrite;

QString formatData = "mm.DD.yyyy";

std::vector<QString> cellRootJson = {"Работы", "Культуры"};

bool createFile() {
    QString fileName = userName + ".json";
    QFile file(fileName);
    // Проверяем существование
    if (file.exists()) {
        qDebug() << "Файл уже существует";
    } else {
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QJsonObject newFile;
            newFile[cellRootJson[0]] = QJsonObject();
            newFile[cellRootJson[1]] = QJsonObject();

            file.write(QJsonDocument(newFile).toJson());
            file.close();
            qDebug() << "Файл создан успешно";
        } else {
            qDebug() << "Ошибка создания файла:" << file.errorString();
        }
    }
    fileRead.setFileName(fileName);
    fileWrite.setFileName(fileName);
    return true;
}

QJsonObject getData(QString name) {
    QString nameFile = userName + ".json";
    fileRead.open(QIODevice::ReadOnly);

    QByteArray data = fileRead.readAll();
    fileRead.close();
    QJsonDocument doc = QJsonDocument::fromJson(data);

    QJsonObject root = doc.object();

    return root[name].toObject();
}

QJsonObject getRoot() {
    QString nameFile = userName + ".json";
    fileRead.open(QIODevice::ReadOnly);

    QByteArray data = fileRead.readAll();
    fileRead.close();
    QJsonDocument doc = QJsonDocument::fromJson(data);

    return doc.object();
}

void initJobs() {
    listJobs.resize(5);
    job thisJob;

    thisJob.name = "Полив";
    thisJob.color = Qt::blue;
    listJobs[0] = thisJob;

    thisJob.name = "Посадка";
    thisJob.color = (Qt::yellow);
    listJobs[1] = thisJob;

    thisJob.name = "Обрезка";
    thisJob.color = (Qt::red);
    listJobs[2] = thisJob;

    thisJob.name = "Удобрение";
    thisJob.color = (Qt::cyan);
    listJobs[3] = thisJob;

    thisJob.name = "Сбор";
    thisJob.color = (Qt::gray);
    listJobs[4] = thisJob;
}
