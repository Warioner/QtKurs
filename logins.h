#ifndef LOGINS_H
#define LOGINS_H

#include "global.h"

namespace Ui {
class logins;
}

class logins : public QDialog {
    Q_OBJECT

public:
    explicit logins(QWidget *parent = nullptr);
    ~logins();

private slots:
    void login();
    void closes();

private:
    Ui::logins *ui;
};

#endif // LOGINS_H
