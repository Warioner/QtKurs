#ifndef ADDJOB_H
#define ADDJOB_H

#include "global.h"

namespace Ui {
class addJob;
}

class addJob : public QDialog {
    Q_OBJECT

public:
    explicit addJob(QWidget *parent = nullptr);
    ~addJob();
    void updateCalend();
    void updateData();

signals:
    void exAddJob();
    void updateCal();
    void clearDate(const QDate date);

private slots:
    void exits();
    void changeRecom();
    void addWork();
    void removeJob();

private:
    Ui::addJob *ui;
};

#endif // ADDJOB_H
