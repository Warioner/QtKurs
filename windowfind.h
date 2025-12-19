#ifndef WINDOWFIND_H
#define WINDOWFIND_H

#include "global.h"

namespace Ui {
class windowFind;
}

class windowFind : public QDialog {
    Q_OBJECT

public:
    explicit windowFind(QWidget *parent = nullptr);

    ~windowFind();

private slots:
    void exits();
    void sends();
    void clearSlot();

signals:
    void filt();
    void clears();

    void kult(QString);
    void work(QString);
    void season(QString);

private:
    Ui::windowFind *ui;
};

#endif // WINDOWFIND_H
