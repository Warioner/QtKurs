#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "global.h"
#include "windowfind.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    connect(ui->buttonJob, &QPushButton::clicked, this, &MainWindow::openAddJob);
    connect(ui->buttonSearch, &QPushButton::clicked, this,
            &MainWindow::openSearch);
    connect(ui->buttonFiltr, &QPushButton::clicked, this, &MainWindow::openFilt);
    connect(ui->buttonKult, &QPushButton::clicked, this,
            &MainWindow::openAddKult);
    connect(ui->calendarWidget, &QCalendarWidget::selectionChanged, this,
            &MainWindow::sendDate);
    connect(ui->action, &QAction::triggered, this, &MainWindow::importCal);
        connect(ui->action_2, &QAction::triggered, this, &MainWindow::exportCal);
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::importCal()
{
    fileWrite.open(QIODevice::WriteOnly | QIODevice::Text);

    QString fileName = QFileDialog::getOpenFileName(this, "Выбрать JSON файл", "", "JSON файлы .json");

    if(fileName.isEmpty()) return;

    QFile file(fileName);

    file.open(QIODevice::ReadOnly);

    QByteArray data = file.readAll();
    file.close();
    QJsonDocument doc = QJsonDocument::fromJson(data);

    fileWrite.write(doc.toJson());
    fileWrite.close();
    this->updateCalend();
}

void MainWindow::exportCal()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить JSON файл", "", "JSON файлы .json");

    if(fileName.isEmpty()) return;

    if(!fileName.contains(".json")) fileName +=".json";

    QFile file(fileName);
    file.open(QIODevice::WriteOnly | QIODevice::Text);



    QJsonDocument doc(getRoot());
    file.write(doc.toJson());
    file.close();
}

void MainWindow::sendDate() {
    emit startDate(ui->calendarWidget->selectedDate());
}

void MainWindow::initFile() {

    createFile();
    this->updateCalend();
}

void MainWindow::updateCalend() {

    QJsonObject root = getRoot();

    QJsonObject workes = getData(cellRootJson[0]);

    QStringList fieldNames = workes.keys();

    for (const QString &fieldName : fieldNames) {

        QJsonObject thisWork = workes[fieldName].toObject();

        QDate thisDate = QDate::fromString(fieldName, "dd.MM.yyyy");
        bool flag = true;

        if (!(thisWork["культура"] == filterKult || filterKult == "")) {

            flag = false;
        }

        if (!(thisWork["тип"] == filterWork || filterWork == "")) {

            flag = false;
        }

        switch (thisDate.month()) {
        case 1:
        case 2:
        case 12:
            if (!(filterSeason == "Зима" || filterSeason == "")) {
                flag = false;
            }

            break;
        case 3:
        case 4:
        case 5:
            if (!(filterSeason == "Весна" || filterSeason == "")) {
                flag = false;
            }

            break;
        case 6:
        case 7:
        case 8:
            if (!(filterSeason == "Лето" || filterSeason == "")) {
                flag = false;
            }

            break;
        case 9:
        case 10:
        case 11:
            if (!(filterSeason == "Осень" || filterSeason == "")) {
                flag = false;
            }

            break;
        default:
            break;
        }
        if (!flag) {
            QTextCharFormat defaultFormat;
            ui->calendarWidget->setDateTextFormat(thisDate, defaultFormat);
            continue;
        }

        QTextCharFormat highlightFormat;

        for (const job &job : listJobs) {

            if (thisWork["тип"] == job.name) {
                highlightFormat.setBackground(job.color);
                ui->calendarWidget->setDateTextFormat(thisDate, highlightFormat);

            }
        }
    }
    this->earkyWork();
}

void MainWindow::openAddJob() {
    if (aj == NULL) {
        aj = new addJob;
        connect(this->aj, &addJob::exAddJob, this, &MainWindow::closeAddJob);
        connect(this->aj, &addJob::updateCal, this, &MainWindow::updateCalend);
        connect(this->aj, &addJob::clearDate, this, &MainWindow::clearDate);
    }
    aj->show();
    return;
}

void MainWindow::openAddKult() {
    if (ak == NULL) {
        ak = new addKult;
        connect(this->ak, &addKult::exKult, this, &MainWindow::closeAddKult);
    }
    ak->show();
    return;
}

void MainWindow::openFilt() {
    if (wf == NULL) {
        wf = new windowFind;
        connect(this->wf, &windowFind::filt, this, &MainWindow::closeFilt);
        connect(this->wf, &windowFind::clears, this, &MainWindow::clearFilt);
        connect(this->wf, &windowFind::kult, this, &MainWindow::editKult);
        connect(this->wf, &windowFind::work, this, &MainWindow::editWork);
        connect(this->wf, &windowFind::season, this, &MainWindow::editSeason);
    }
    wf->show();
    return;
}

void MainWindow::editWork(QString data) {
    filterWork = data;
    qDebug() << "Change flterWork " << data;
    this->updateCalend();
}

void MainWindow::editSeason(QString data) {
    filterSeason = data;
    qDebug() << "Change filterSeason " << data;
    this->updateCalend();
}

void MainWindow::editKult(QString data) {
    filterKult = data;
    qDebug() << "Change filterKult " << data;
    this->updateCalend();
}

void MainWindow::openSearch() {
    if (ws == NULL) {
        ws = new windowSearch(this);
        connect(ws, &windowSearch::needSr, this, &MainWindow::SelectDay);
    }
    MainWindow::sendDate();
    ws->show();
    return;
}

void MainWindow::closeFilt() {
    wf->close();
    return;
}

void MainWindow::closeAddJob() {
    aj->close();
    return;
}

void MainWindow::closeAddKult() {
    ak->close();
    return;
}

void MainWindow::clearFilt() {
    filterKult = "";
    filterSeason = "";
    filterWork = "";
    qDebug() << "Cleaf filter";
    this->updateCalend();
    return;
}

void MainWindow::clearDate(const QDate Date) {
    QTextCharFormat defaultFormat;
    ui->calendarWidget->setDateTextFormat(Date, defaultFormat);
}

void MainWindow::earkyWork() {
    QDate thisdate = QDate::currentDate();
    QDate minDate;
    bool flag = false;
    int minComp = 365;

    QJsonObject workes = getData(cellRootJson[0]);

    QStringList fieldNames = workes.keys();

    for (const QString &fieldName : fieldNames) {
        if (thisdate.daysTo(QDate::fromString(fieldName, "dd.MM.yyyy")) >= 0 &&
            thisdate.daysTo(QDate::fromString(fieldName, "dd.MM.yyyy")) < minComp) {
            flag = true;
            minComp = thisdate.daysTo(QDate::fromString(fieldName, "dd.MM.yyyy"));
            minDate = QDate::fromString(fieldName, "dd.MM.yyyy");
        }
    }

    if (!flag) {
        ui->textBrowser->setPlainText("Работы нет, отдыхайте");
    } else {
        QJsonObject minWorks = workes[minDate.toString("dd.MM.yyyy")].toObject();
        QString Days;
        if (minComp == 0)
            Days = "Сегодня\n";
        else
            Days = "Осталось " + QString::number(minComp) + " дней\n";
        ui->textBrowser->setPlainText(
            Days + "Работа: " + minWorks["тип"].toString() + "\n" +
            "Культура: " + minWorks["культура"].toString() +
            "\n"
                                                                                                                     "Примечание: " +
            minWorks["примечание"].toString());
    }
}

void MainWindow::SelectDay(const QDate Date) {
    ui->calendarWidget->setSelectedDate(Date);
}
