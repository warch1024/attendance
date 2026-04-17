/********************************************************************************
** Form generated from reading UI file 'attendance_terminal.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ATTENDANCE_TERMINAL_H
#define UI_ATTENDANCE_TERMINAL_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>
#include "QVideoWidget"

QT_BEGIN_NAMESPACE

class Ui_AttendanceTerminal
{
public:
    QWidget *centralwidget;
    QVideoWidget *widget_camera_video_window;
    QPushButton *pushButton_back_login;
    QGraphicsView *graphicsView_dis_captured;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *AttendanceTerminal)
    {
        if (AttendanceTerminal->objectName().isEmpty())
            AttendanceTerminal->setObjectName(QString::fromUtf8("AttendanceTerminal"));
        AttendanceTerminal->resize(800, 480);
        AttendanceTerminal->setStyleSheet(QString::fromUtf8("background-image: url(:/new/prefix1/resources/bg3.png);"));
        centralwidget = new QWidget(AttendanceTerminal);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        widget_camera_video_window = new QVideoWidget(centralwidget);
        widget_camera_video_window->setObjectName(QString::fromUtf8("widget_camera_video_window"));
        widget_camera_video_window->setGeometry(QRect(10, 0, 581, 421));
        widget_camera_video_window->setStyleSheet(QString::fromUtf8(""));
        pushButton_back_login = new QPushButton(centralwidget);
        pushButton_back_login->setObjectName(QString::fromUtf8("pushButton_back_login"));
        pushButton_back_login->setGeometry(QRect(690, 350, 81, 31));
        graphicsView_dis_captured = new QGraphicsView(centralwidget);
        graphicsView_dis_captured->setObjectName(QString::fromUtf8("graphicsView_dis_captured"));
        graphicsView_dis_captured->setGeometry(QRect(720, 20, 31, 21));
        AttendanceTerminal->setCentralWidget(centralwidget);
        menubar = new QMenuBar(AttendanceTerminal);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 800, 25));
        AttendanceTerminal->setMenuBar(menubar);
        statusbar = new QStatusBar(AttendanceTerminal);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        AttendanceTerminal->setStatusBar(statusbar);

        retranslateUi(AttendanceTerminal);

        QMetaObject::connectSlotsByName(AttendanceTerminal);
    } // setupUi

    void retranslateUi(QMainWindow *AttendanceTerminal)
    {
        AttendanceTerminal->setWindowTitle(QCoreApplication::translate("AttendanceTerminal", "MainWindow", nullptr));
        pushButton_back_login->setText(QCoreApplication::translate("AttendanceTerminal", "\350\277\224\345\233\236\347\231\273\345\275\225", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AttendanceTerminal: public Ui_AttendanceTerminal {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ATTENDANCE_TERMINAL_H
