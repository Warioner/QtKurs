#include "global.h"
#include "logins.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    initJobs();
    logins w;
    w.show();
    return a.exec();
}
