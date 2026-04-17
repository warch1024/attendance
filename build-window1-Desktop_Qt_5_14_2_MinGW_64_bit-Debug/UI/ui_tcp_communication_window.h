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
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_tcp_communication_window
{
public:
    QWidget *centralwidget;
    QPushButton *tcp_cw_back_bt;
    QTextEdit *textEdit_tcp_cw_send_to_server;
    QLabel *tcp_cw_server_info_lb;
    QPushButton *pushButton_tcp_cw_send;
    QTextBrowser *textBrowser_tcp_cw_dis_server_msg;
    QLabel *label_2;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *tcp_communication_window)
    {
        if (tcp_communication_window->objectName().isEmpty())
            tcp_communication_window->setObjectName(QString::fromUtf8("tcp_communication_window"));
        tcp_communication_window->resize(800, 480);
        centralwidget = new QWidget(tcp_communication_window);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        tcp_cw_back_bt = new QPushButton(centralwidget);
        tcp_cw_back_bt->setObjectName(QString::fromUtf8("tcp_cw_back_bt"));
        tcp_cw_back_bt->setGeometry(QRect(710, 393, 71, 31));
        textEdit_tcp_cw_send_to_server = new QTextEdit(centralwidget);
        textEdit_tcp_cw_send_to_server->setObjectName(QString::fromUtf8("textEdit_tcp_cw_send_to_server"));
        textEdit_tcp_cw_send_to_server->setGeometry(QRect(480, 100, 251, 81));
        tcp_cw_server_info_lb = new QLabel(centralwidget);
        tcp_cw_server_info_lb->setObjectName(QString::fromUtf8("tcp_cw_server_info_lb"));
        tcp_cw_server_info_lb->setGeometry(QRect(480, 80, 311, 20));
        pushButton_tcp_cw_send = new QPushButton(centralwidget);
        pushButton_tcp_cw_send->setObjectName(QString::fromUtf8("pushButton_tcp_cw_send"));
        pushButton_tcp_cw_send->setGeometry(QRect(630, 190, 101, 31));
        textBrowser_tcp_cw_dis_server_msg = new QTextBrowser(centralwidget);
        textBrowser_tcp_cw_dis_server_msg->setObjectName(QString::fromUtf8("textBrowser_tcp_cw_dis_server_msg"));
        textBrowser_tcp_cw_dis_server_msg->setGeometry(QRect(480, 240, 251, 101));
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(480, 220, 201, 16));
        tcp_communication_window->setCentralWidget(centralwidget);
        menubar = new QMenuBar(tcp_communication_window);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 800, 25));
        tcp_communication_window->setMenuBar(menubar);
        statusbar = new QStatusBar(tcp_communication_window);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        tcp_communication_window->setStatusBar(statusbar);

        retranslateUi(tcp_communication_window);

        QMetaObject::connectSlotsByName(tcp_communication_window);
    } // setupUi

    void retranslateUi(QMainWindow *tcp_communication_window)
    {
        tcp_communication_window->setWindowTitle(QCoreApplication::translate("tcp_communication_window", "MainWindow", nullptr));
        tcp_cw_back_bt->setText(QCoreApplication::translate("tcp_communication_window", "\350\277\224\345\233\236", nullptr));
        tcp_cw_server_info_lb->setText(QCoreApplication::translate("tcp_communication_window", "\345\267\262\350\277\236\346\216\245\350\207\263\346\234\215\345\212\241\345\231\250", nullptr));
        pushButton_tcp_cw_send->setText(QCoreApplication::translate("tcp_communication_window", "\345\217\221\351\200\201\347\273\231\346\234\215\345\212\241\345\231\250", nullptr));
        label_2->setText(QCoreApplication::translate("tcp_communication_window", "\346\234\215\345\212\241\345\231\250\345\217\221\346\235\245\347\232\204\344\277\241\346\201\257\357\274\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class tcp_communication_window: public Ui_tcp_communication_window {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TCP_COMMUNICATION_WINDOW_H
