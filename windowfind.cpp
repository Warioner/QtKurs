#include "windowfind.h"
#include "ui_windowfind.h"
#include <QDebug>

windowFind::windowFind(QWidget *parent)
    : QDialog(parent), ui(new Ui::windowFind) {
    ui->setupUi(this);
    connect(ui->pushButton_3, &QPushButton::clicked, this, &windowFind::sends);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &windowFind::exits);
    connect(ui->pushButton, &QPushButton::clicked, this, &windowFind::clearSlot);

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
    for(const job &job : listJobs)
    {
        ui->comboBox_3->addItem(job.name);
    }
}

windowFind::~windowFind() { delete ui; }

void windowFind::exits() {
    emit filt();
    return;
}

void windowFind::clearSlot() {
    emit clears();
    ui->comboBox->setCurrentIndex(0);
    ui->comboBox_2->setCurrentIndex(0);
    ui->comboBox_3->setCurrentIndex(0);
    return;
}

void windowFind::sends() {
    QString filt1 = ui->comboBox->currentText();
    if (filt1 != "...") {
        emit kult(filt1);
    }
    QString filt2 = ui->comboBox_2->currentText();
    if (filt2 != "...") {
        emit season(filt2);
    }
    QString filt3 = ui->comboBox_3->currentText();
    if (filt3 != "...") {
        emit work(filt3);
    }
}
