#include "addjob.h"
#include "ui_addjob.h"

addJob::addJob(QWidget *parent) : QDialog(parent), ui(new Ui::addJob) {
    ui->setupUi(this);
    connect(ui->pushButton, &QPushButton::clicked, this, &addJob::exits);
    connect(ui->dateEdit, &QDateEdit::dateChanged, this, &addJob::changeRecom);
    connect(ui->comboBox, &QComboBox::currentTextChanged,
            this, &addJob::changeRecom);
    connect(ui->comboBox_2, &QComboBox::currentTextChanged,
            this, &addJob::changeRecom);
    connect(ui->pushButton_3, &QPushButton::clicked, this, &addJob::removeJob);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &addJob::addWork);

    ui->dateEdit->setDate(QDate::currentDate());
    ui->dateEdit->calendarWidget()->setVerticalHeaderFormat(
        QCalendarWidget::NoVerticalHeader);

    QJsonObject cultures = getData(cellRootJson[1]);

    QStringList fieldNames = cultures.keys();

    for (const QString &fieldName : fieldNames) {
        ui->comboBox_2->addItem(fieldName);
    }

    for(const job &job : listJobs)
    {
        ui->comboBox->addItem(job.name);
    }


    this->changeRecom();
    this->updateCalend();
    ui->pushButton_3->setEnabled(false);
}

addJob::~addJob() { delete ui; }

void addJob::exits() { emit exAddJob(); }

void addJob::updateData() {

    QJsonObject workes = getData(cellRootJson[0]);

    if (workes.contains(ui->dateEdit->date().toString("dd.MM.yyyy"))) {
        QJsonObject thisWorkes =
            workes[ui->dateEdit->date().toString("dd.MM.yyyy")].toObject();
        ui->comboBox->setCurrentText(thisWorkes["тип"].toString());
        ui->comboBox->setCurrentText(thisWorkes["культура"].toString());
        ui->textEdit->setPlainText(thisWorkes["примечание"].toString());
        ui->pushButton_3->setEnabled(true);
    } else {
        ui->pushButton_3->setEnabled(false);
    }
}


void addJob::changeRecom() {
    QDate thisDate = ui->dateEdit->date();
    QString startDate;
    QString endDate;

    QJsonObject cultures = getData(cellRootJson[1]);

    QJsonObject thisKult = cultures[ui->comboBox_2->currentText()].toObject();

    QString thisWork = ui->comboBox->currentText();

    if (thisWork == "Полив") {
        startDate = thisKult["Начало Полив"].toString();
        endDate = thisKult["Конец Полив"].toString();
    } else if (thisWork == "Обрезка") {
        startDate = thisKult["Начало Обрезка"].toString();
        endDate = thisKult["Конец Обрезка"].toString();
    } else if (thisWork == "Посадка") {
        startDate = thisKult["Начало Посадки"].toString();
        endDate = thisKult["Конец Посадки"].toString();
    } else if (thisWork == "Сбор") {
        startDate = thisKult["Начало Сбор"].toString();
        endDate = thisKult["Конец Сбор"].toString();
    } else if (thisWork == "Удобрение") {
        startDate = thisKult["Начало Удобрение"].toString();
        endDate = thisKult["Конец Удобрение"].toString();
    }

    QString MessageRec = " Рекомендовано\n с " + startDate + " по " + endDate;
    ui->textBrowser_5->setText(MessageRec);

    updateData();
}


void addJob::addWork() {

    QJsonObject root = getRoot();
    QJsonObject workes = getData(cellRootJson[0]);

    if (!fileWrite.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        qDebug() << "Не удалось открыть файл для чтения";
        QMessageBox::critical(this, "Ошибка", "Не удалось открыть файл");
        return;
    }

    QJsonObject newWork = QJsonObject();
    newWork["тип"] = ui->comboBox->currentText();
    newWork["культура"] = ui->comboBox_2->currentText();
    newWork["примечание"] = ui->textEdit->toPlainText();

    workes[ui->dateEdit->date().toString("dd.MM.yyyy")] = newWork;

    root[cellRootJson[0]] = workes;

    qDebug() << root;
    fileWrite.write(QJsonDocument(root).toJson());
    fileWrite.close();

    emit updateCal();
    this->updateCalend();
    ui->pushButton_3->setEnabled(true);
}

void addJob::updateCalend() {

    QJsonObject workes = getData(cellRootJson[0]);

    QStringList fieldNames = workes.keys();

    for (const QString &fieldName : fieldNames) {
        QJsonObject thisWork = workes[fieldName].toObject();
        QDate thisDate = QDate::fromString(fieldName, "dd.MM.yyyy");

        QTextCharFormat highlightFormat;
        for(const job &job : listJobs)
        {
            if(thisWork["тип"] == job.name) highlightFormat.setBackground(job.color);
        }

        ui->dateEdit->calendarWidget()->setDateTextFormat(thisDate,
                                                          highlightFormat);
    }
}

void addJob::removeJob() {


    QJsonObject root = getRoot();

    QJsonObject workes = getData(cellRootJson[0]);

    workes.remove(ui->dateEdit->date().toString("dd.MM.yyyy"));
    workes.keys().sort();
    root[cellRootJson[0]] = workes;

    if (!fileWrite.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        qDebug() << "Не удалось открыть файл для чтения";
        QMessageBox::critical(this, "Ошибка", "Не удалось открыть файл");
        return;
    }

    root.keys().sort();
    fileWrite.write(QJsonDocument(root).toJson());
    fileWrite.close();

    QTextCharFormat defaultFormat;
    ui->dateEdit->calendarWidget()->setDateTextFormat(ui->dateEdit->date(),
                                                      defaultFormat);

    ui->pushButton_3->setEnabled(false);

    emit updateCal();
    this->updateCalend();
    emit clearDate(ui->dateEdit->date());
}
