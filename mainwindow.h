#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "addjob.h"
#include "addkult.h"
#include "global.h"
#include "windowfind.h"
#include "windowsearch.h"
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    windowFind *wf = NULL;
    windowSearch *ws = NULL;
    addJob *aj = NULL;
    addKult *ak = NULL;
    void initFile();

    std::vector<QJsonObject> works;

signals:
    void startDate(const QDate date);

private slots:
    void updateCalend();
    void openAddJob();
    void openAddKult();
    void openFilt();
    void openSearch();
    void closeFilt();
    void clearFilt();
    void closeAddJob();
    void closeAddKult();
    void clearDate(const QDate Date);
    void earkyWork();
    void sendDate();
    void SelectDay(const QDate Date);
    void importCal();
    void exportCal();

    void editWork(QString data);
    void editSeason(QString data);
    void editKult(QString data);

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
