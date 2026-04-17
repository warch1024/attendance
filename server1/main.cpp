#include "login_window.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    //QApplication类管理整个qt工程-界面刷新，信号与槽函数（整个qt工程的）
    QApplication a(argc, argv);
   MainWindow w;
   w.show();

    return a.exec();    //exec()进入时间循环刷新主界面
}
