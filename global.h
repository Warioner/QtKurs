#ifndef GLOBAL_H
#define GLOBAL_H

#include <QCalendar>
#include <QCalendarWidget>
#include <QDebug>
#include <QDialog>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>
#include <QPushButton>
#include <QString>
#include <QTextBrowser>
#include <QTextCharFormat>
#include <QTextEdit>
#include <QTimeEdit>
#include <QFileDialog>
#include <QCryptographicHash>
#include <QByteArray>
#include <vector>

extern QString userName;

extern QString filterKult;
extern QString filterSeason;
extern QString filterWork;

extern QString formatData;

extern QFile fileRead;
extern QFile fileWrite;

extern bool createFile();
extern void initJobs();

struct job {
    QString name;
    Qt::GlobalColor color;
};

extern std::vector<QString> cellRootJson;
extern std::vector<job> listJobs;

extern QJsonObject getData(QString name);
extern QJsonObject getRoot();

#endif // GLOBAL_H
