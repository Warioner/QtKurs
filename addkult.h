#ifndef ADDKULT_H
#define ADDKULT_H

#include "global.h"

namespace Ui {
class addKult;
}

class addKult : public QDialog {
    Q_OBJECT

signals:
    void exKult();

public:
    explicit addKult(QWidget *parent = nullptr);
    ~addKult();

private slots:
    void exits();
    void addNewKult();

private:
    Ui::addKult *ui;
};

#endif // ADDKULT_H
