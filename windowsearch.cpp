#include "windowsearch.h"
#include "mainwindow.h"
#include "ui_windowsearch.h"
#include <QJsonDocument>
#include <QMessageBox>

windowSearch::windowSearch(QWidget *parent)
    : QDialog(parent), ui(new Ui::windowSearch) {
    ui->setupUi(this);
    MainWindow *mainWindows = qobject_cast<MainWindow *>(parent);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &windowSearch::exits);
    connect(ui->pushButton_3, &QPushButton::clicked, this, &windowSearch::searc);

    connect(mainWindows, &MainWindow::startDate, this, &windowSearch::setDate);

    ui->comboBox->addItem("...");

    QJsonObject cultures = getData(cellRootJson[1]);

    QStringList fieldNames = cultures.keys();

    for (const QString &fieldName : fieldNames) {
        ui->comboBox->addItem(fieldName);
    }

    ui->comboBox_2->addItem("...");
    ui->comboBox_2->addItem("Зима");
    ui->comboBox_2->addItem("Весна");
    ui->comboBox_2->addItem("Лето");
    ui->comboBox_2->addItem("Осень");

    ui->comboBox_3->addItem("...");
    for (const job &job : listJobs) {
        ui->comboBox_3->addItem(job.name);
    }
}

windowSearch::~windowSearch() { delete ui; }

void windowSearch::searc() {
    QDate Date = this->startDate;
    QDate needDate;
    QDate firstDate = Date;
    bool flag = false;

    QJsonObject workes = getData(cellRootJson[0]);
    QJsonObject thisWorkes;
    QStringList fieldNames = workes.keys();
    QJsonObject tew;

    for (const QString &fieldName : fieldNames) {
        if (firstDate == this->startDate)
            firstDate = QDate::fromString(fieldName, "dd.MM.yyyy");

        qDebug() << fieldName;
        if (this->startDate.daysTo(QDate::fromString(fieldName, "dd.MM.yyyy")) <= 0)
            continue;

        else {
            tew = workes[fieldName].toObject();

            if ((tew["тип"].toString() == ui->comboBox_3->currentText() ||
                 ui->comboBox_3->currentText() == "...") &&
                (tew["культура"] == ui->comboBox->currentText() ||
                                                                                                                       ui->comboBox->currentText() == "...")) {

                QString searchSeason = ui->comboBox_2->currentText();

                bool flages = false;
                switch (QDate::fromString(fieldName, "dd.MM.yyyy").month()) {
                case 1:
                case 2:
                case 12:
                    if ((searchSeason == "Зима" || searchSeason == "...")) {
                        flages = true;
                    }
                    qDebug() << "З";
                    break;
                case 3:
                case 4:
                case 5:
                    if ((searchSeason == "Весна" || searchSeason == "...")) {
                        flages = true;
                    }
                    qDebug() << "В";
                    break;
                case 6:
                case 7:
                case 8:
                    if ((searchSeason == "Лето" || searchSeason == "...")) {
                        flages = true;
                    }
                    qDebug() << "Л";
                    break;
                case 9:
                case 10:
                case 11:
                    if ((searchSeason == "Осень" || searchSeason == "")) {
                        flages = true;
                    }

                    break;
                default:
                    break;
                }

                if (flages) {

                    flag = true;
                    thisWorkes = tew;
                    needDate = QDate::fromString(fieldName, "dd.MM.yyyy");
                    break;
                }
            }
        }
    }

    if (flag) {
        emit needSr(needDate);
        return;
    }

    for (const QString &fieldName : fieldNames) {
        if (firstDate == this->startDate)
            firstDate = QDate::fromString(fieldName, "dd.MM.yyyy");

        qDebug() << fieldName;
        if (this->startDate.daysTo(QDate::fromString(fieldName, "dd.MM.yyyy")) >= 0)
            continue;

        else {
            tew = workes[fieldName].toObject();

            if ((tew["тип"].toString() == ui->comboBox_3->currentText() ||
                 ui->comboBox_3->currentText() == "...") &&
                (tew["культура"] == ui->comboBox->currentText() ||
                                                                                                                       ui->comboBox->currentText() == "...")) {

                QString searchSeason = ui->comboBox_2->currentText();

                bool flages = false;
                switch (QDate::fromString(fieldName, "dd.MM.yyyy").month()) {
                case 1:
                case 2:
                case 12:
                    if ((searchSeason == "Зима" || searchSeason == "...")) {
                        flages = true;
                    }
                    qDebug() << "З";
                    break;
                case 3:
                case 4:
                case 5:
                    if ((searchSeason == "Весна" || searchSeason == "...")) {
                        flages = true;
                    }
                    qDebug() << "В";
                    break;
                case 6:
                case 7:
                case 8:
                    if ((searchSeason == "Лето" || searchSeason == "...")) {
                        flages = true;
                    }
                    qDebug() << "Л";
                    break;
                case 9:
                case 10:
                case 11:
                    if ((searchSeason == "Осень" || searchSeason == "")) {
                        flages = true;
                    }

                    break;
                default:
                    break;
                }

                if (flages) {

                    flag = true;
                    thisWorkes = tew;
                    needDate = QDate::fromString(fieldName, "dd.MM.yyyy");
                    break;
                }
            }
        }
    }

    if (flag) {
        emit needSr(needDate);
        return;
    } else {

        QMessageBox::critical(this, "Не найдено", "Работа не найдена");
    }
}

void windowSearch::exits() { emit exSr(); }

void windowSearch::setDate(QDate Date) { this->startDate = Date; }
