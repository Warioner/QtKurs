#ifndef WINDOWSEARCH_H
#define WINDOWSEARCH_H

#include "global.h"

namespace Ui {
class windowSearch;
}

class windowSearch : public QDialog {
    Q_OBJECT

public:
    explicit windowSearch(QWidget *parent = nullptr);
    ~windowSearch();
    void setDate(const QDate Date);
    QDate startDate;

private slots:
    void exits();
    void searc();

signals:
    void exSr();
    void needSr(QDate date);

private:
    Ui::windowSearch *ui;
};

#endif // WINDOWSEARCH_H
