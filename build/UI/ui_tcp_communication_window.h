/********************************************************************************
** Form generated from reading UI file 'tcp_communication_window.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TCP_COMMUNICATION_WINDOW_H
#define UI_TCP_COMMUNICATION_WINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_tcp_communication_window
{
public:
    QWidget *centralwidget;
    QStackedWidget *stackedWidget;
    QWidget *page_leave_management;
    QLabel *label;
    QListWidget *listWidget_leave_application;
    QTableView *tableView_application_detail;
    QLabel *label_3;
    QPushButton *pushButton_approval;
    QPushButton *pushButton_rejected;
    QWidget *page_employee_management;
    QLineEdit *lineEdit_des_ip;
    QLineEdit *lineEdit_des_port;
    QLabel *tcp_cw_server_info_lb;
    QTextEdit *textEdit_tcp_cw_send_to_server;
    QPushButton *pushButton_tcp_cw_send;
    QLabel *label_2;
    QTextBrowser *textBrowser_tcp_cw_dis_server_msg;
    QPushButton *pushButton_leave_management;
    QPushButton *pushButton_employee_management;
    QPushButton *tcp_cw_back_bt;
    QMenuBar *menubar;

    void setupUi(QMainWindow *tcp_communication_window)
    {
        if (tcp_communication_window->objectName().isEmpty())
            tcp_communication_window->setObjectName(QString::fromUtf8("tcp_communication_window"));
        tcp_communication_window->resize(800, 480);
        tcp_communication_window->setStyleSheet(QString::fromUtf8("gridline-color: rgb(83, 176, 137);"));
        centralwidget = new QWidget(tcp_communication_window);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName(QString::fromUtf8("stackedWidget"));
        stackedWidget->setGeometry(QRect(0, 30, 801, 391));
        stackedWidget->setStyleSheet(QString::fromUtf8(""));
        page_leave_management = new QWidget();
        page_leave_management->setObjectName(QString::fromUtf8("page_leave_management"));
        label = new QLabel(page_leave_management);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(210, 0, 161, 21));
        listWidget_leave_application = new QListWidget(page_leave_management);
        listWidget_leave_application->setObjectName(QString::fromUtf8("listWidget_leave_application"));
        listWidget_leave_application->setGeometry(QRect(380, 0, 421, 161));
        tableView_application_detail = new QTableView(page_leave_management);
        tableView_application_detail->setObjectName(QString::fromUtf8("tableView_application_detail"));
        tableView_application_detail->setGeometry(QRect(0, 160, 801, 231));
        label_3 = new QLabel(page_leave_management);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(0, 140, 101, 21));
        pushButton_approval = new QPushButton(page_leave_management);
        pushButton_approval->setObjectName(QString::fromUtf8("pushButton_approval"));
        pushButton_approval->setGeometry(QRect(250, 30, 119, 30));
        pushButton_rejected = new QPushButton(page_leave_management);
        pushButton_rejected->setObjectName(QString::fromUtf8("pushButton_rejected"));
        pushButton_rejected->setGeometry(QRect(250, 70, 119, 30));
        stackedWidget->addWidget(page_leave_management);
        page_employee_management = new QWidget();
        page_employee_management->setObjectName(QString::fromUtf8("page_employee_management"));
        lineEdit_des_ip = new QLineEdit(page_employee_management);
        lineEdit_des_ip->setObjectName(QString::fromUtf8("lineEdit_des_ip"));
        lineEdit_des_ip->setGeometry(QRect(220, 30, 161, 23));
        lineEdit_des_port = new QLineEdit(page_employee_management);
        lineEdit_des_port->setObjectName(QString::fromUtf8("lineEdit_des_port"));
        lineEdit_des_port->setGeometry(QRect(290, 120, 81, 23));
        tcp_cw_server_info_lb = new QLabel(page_employee_management);
        tcp_cw_server_info_lb->setObjectName(QString::fromUtf8("tcp_cw_server_info_lb"));
        tcp_cw_server_info_lb->setGeometry(QRect(60, 180, 311, 20));
        textEdit_tcp_cw_send_to_server = new QTextEdit(page_employee_management);
        textEdit_tcp_cw_send_to_server->setObjectName(QString::fromUtf8("textEdit_tcp_cw_send_to_server"));
        textEdit_tcp_cw_send_to_server->setGeometry(QRect(10, 70, 251, 81));
        pushButton_tcp_cw_send = new QPushButton(page_employee_management);
        pushButton_tcp_cw_send->setObjectName(QString::fromUtf8("pushButton_tcp_cw_send"));
        pushButton_tcp_cw_send->setGeometry(QRect(570, 220, 101, 31));
        label_2 = new QLabel(page_employee_management);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(150, 230, 201, 16));
        textBrowser_tcp_cw_dis_server_msg = new QTextBrowser(page_employee_management);
        textBrowser_tcp_cw_dis_server_msg->setObjectName(QString::fromUtf8("textBrowser_tcp_cw_dis_server_msg"));
        textBrowser_tcp_cw_dis_server_msg->setGeometry(QRect(300, 260, 251, 101));
        stackedWidget->addWidget(page_employee_management);
        pushButton_leave_management = new QPushButton(centralwidget);
        pushButton_leave_management->setObjectName(QString::fromUtf8("pushButton_leave_management"));
        pushButton_leave_management->setGeometry(QRect(0, 0, 91, 30));
        pushButton_employee_management = new QPushButton(centralwidget);
        pushButton_employee_management->setObjectName(QString::fromUtf8("pushButton_employee_management"));
        pushButton_employee_management->setGeometry(QRect(90, 0, 91, 30));
        tcp_cw_back_bt = new QPushButton(centralwidget);
        tcp_cw_back_bt->setObjectName(QString::fromUtf8("tcp_cw_back_bt"));
        tcp_cw_back_bt->setGeometry(QRect(730, 420, 71, 31));
        tcp_communication_window->setCentralWidget(centralwidget);
        menubar = new QMenuBar(tcp_communication_window);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 800, 25));
        tcp_communication_window->setMenuBar(menubar);

        retranslateUi(tcp_communication_window);

        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(tcp_communication_window);
    } // setupUi

    void retranslateUi(QMainWindow *tcp_communication_window)
    {
        tcp_communication_window->setWindowTitle(QCoreApplication::translate("tcp_communication_window", "MainWindow", nullptr));
        label->setText(QCoreApplication::translate("tcp_communication_window", "\345\276\205\345\244\204\347\220\206\350\257\267\345\201\207\347\224\263\350\257\267\357\274\232", nullptr));
        label_3->setText(QCoreApplication::translate("tcp_communication_window", "\347\224\263\350\257\267\350\257\246\346\203\205\357\274\232", nullptr));
        pushButton_approval->setText(QCoreApplication::translate("tcp_communication_window", "\346\211\271\345\207\206", nullptr));
        pushButton_rejected->setText(QCoreApplication::translate("tcp_communication_window", "\351\251\263\345\233\236", nullptr));
        lineEdit_des_ip->setPlaceholderText(QCoreApplication::translate("tcp_communication_window", "127.0.0.0", nullptr));
        lineEdit_des_port->setPlaceholderText(QCoreApplication::translate("tcp_communication_window", "0", nullptr));
        tcp_cw_server_info_lb->setText(QCoreApplication::translate("tcp_communication_window", "\345\267\262\350\277\236\346\216\245\350\207\263\346\234\215\345\212\241\345\231\250", nullptr));
        pushButton_tcp_cw_send->setText(QCoreApplication::translate("tcp_communication_window", "\345\217\221\351\200\201\347\273\231\346\234\215\345\212\241\345\231\250", nullptr));
        label_2->setText(QCoreApplication::translate("tcp_communication_window", "\346\234\215\345\212\241\345\231\250\345\217\221\346\235\245\347\232\204\344\277\241\346\201\257\357\274\232", nullptr));
        pushButton_leave_management->setText(QCoreApplication::translate("tcp_communication_window", "\350\257\267\345\201\207\347\256\241\347\220\206", nullptr));
        pushButton_employee_management->setText(QCoreApplication::translate("tcp_communication_window", "\345\221\230\345\267\245\347\256\241\347\220\206", nullptr));
        tcp_cw_back_bt->setText(QCoreApplication::translate("tcp_communication_window", "\350\277\224\345\233\236", nullptr));
    } // retranslateUi

};

namespace Ui {
    class tcp_communication_window: public Ui_tcp_communication_window {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TCP_COMMUNICATION_WINDOW_H
