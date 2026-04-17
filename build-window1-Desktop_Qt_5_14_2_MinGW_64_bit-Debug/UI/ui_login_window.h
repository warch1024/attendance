/********************************************************************************
** Form generated from reading UI file 'login_window.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGIN_WINDOW_H
#define UI_LOGIN_WINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actiontest1;
    QWidget *centralwidget;
    QLineEdit *lineEdit;
    QLineEdit *pswlineEdit;
    QPushButton *pushButton_login;
    QPushButton *pushButton_logup;
    QPushButton *pbt_open_tcp_cw;
    QPushButton *pushButton_open_camera;
    QPushButton *pushButton_open_book_manager;
    QPushButton *pushButton_open_attendance;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QLabel *label;
    QSpacerItem *horizontalSpacer_2;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(821, 416);
        MainWindow->setStyleSheet(QString::fromUtf8("QMainWindow{background-image: url(:/new/prefix1/resources/bg3.png);}"));
        actiontest1 = new QAction(MainWindow);
        actiontest1->setObjectName(QString::fromUtf8("actiontest1"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        lineEdit = new QLineEdit(centralwidget);
        lineEdit->setObjectName(QString::fromUtf8("lineEdit"));
        lineEdit->setGeometry(QRect(280, 80, 261, 41));
        lineEdit->setCursor(QCursor(Qt::IBeamCursor));
        lineEdit->setMaxLength(7);
        pswlineEdit = new QLineEdit(centralwidget);
        pswlineEdit->setObjectName(QString::fromUtf8("pswlineEdit"));
        pswlineEdit->setGeometry(QRect(280, 150, 261, 41));
        pswlineEdit->setStyleSheet(QString::fromUtf8("color: rgb(85, 85, 255);\n"
"background-color: rgb(255, 170, 127);"));
        pswlineEdit->setMaxLength(8);
        pushButton_login = new QPushButton(centralwidget);
        pushButton_login->setObjectName(QString::fromUtf8("pushButton_login"));
        pushButton_login->setGeometry(QRect(280, 230, 131, 41));
        QFont font;
        font.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font.setPointSize(12);
        pushButton_login->setFont(font);
        pushButton_login->setStyleSheet(QString::fromUtf8("background-image: url(:/new/prefix1/resources/e1.jpg);"));
        pushButton_logup = new QPushButton(centralwidget);
        pushButton_logup->setObjectName(QString::fromUtf8("pushButton_logup"));
        pushButton_logup->setGeometry(QRect(440, 230, 101, 41));
        pushButton_logup->setFont(font);
        pushButton_logup->setStyleSheet(QString::fromUtf8("background-image: url(:/new/prefix1/resources/e3.jpg);"));
        pbt_open_tcp_cw = new QPushButton(centralwidget);
        pbt_open_tcp_cw->setObjectName(QString::fromUtf8("pbt_open_tcp_cw"));
        pbt_open_tcp_cw->setGeometry(QRect(648, 160, 121, 31));
        pushButton_open_camera = new QPushButton(centralwidget);
        pushButton_open_camera->setObjectName(QString::fromUtf8("pushButton_open_camera"));
        pushButton_open_camera->setGeometry(QRect(660, 250, 101, 31));
        pushButton_open_book_manager = new QPushButton(centralwidget);
        pushButton_open_book_manager->setObjectName(QString::fromUtf8("pushButton_open_book_manager"));
        pushButton_open_book_manager->setGeometry(QRect(660, 310, 101, 24));
        pushButton_open_attendance = new QPushButton(centralwidget);
        pushButton_open_attendance->setObjectName(QString::fromUtf8("pushButton_open_attendance"));
        pushButton_open_attendance->setGeometry(QRect(10, 70, 89, 24));
        layoutWidget = new QWidget(centralwidget);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(10, 0, 801, 51));
        horizontalLayout = new QHBoxLayout(layoutWidget);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        label = new QLabel(layoutWidget);
        label->setObjectName(QString::fromUtf8("label"));
        QFont font1;
        font1.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font1.setPointSize(22);
        label->setFont(font1);
        label->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout->addWidget(label);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 821, 25));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        actiontest1->setText(QCoreApplication::translate("MainWindow", "test1", nullptr));
        lineEdit->setInputMask(QString());
        lineEdit->setText(QString());
        lineEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\350\257\267\350\276\223\345\205\245\346\211\213\346\234\272\345\217\267", nullptr));
        pswlineEdit->setText(QString());
        pswlineEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "\350\257\267\350\276\223\345\205\245\345\257\206\347\240\201", nullptr));
        pushButton_login->setText(QCoreApplication::translate("MainWindow", "\344\270\252\344\272\272\344\277\241\346\201\257\347\256\241\347\220\206", nullptr));
        pushButton_logup->setText(QCoreApplication::translate("MainWindow", "\345\221\230\345\267\245\346\263\250\345\206\214", nullptr));
        pbt_open_tcp_cw->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200TCP\351\200\232\344\277\241\347\252\227\345\217\243", nullptr));
        pushButton_open_camera->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200\347\233\270\346\234\272", nullptr));
        pushButton_open_book_manager->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200\345\233\276\344\271\246\347\256\241\347\220\206", nullptr));
        pushButton_open_attendance->setText(QCoreApplication::translate("MainWindow", "\345\274\200\345\247\213\350\200\203\345\213\244", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\350\200\203\345\213\244\347\256\241\347\220\206", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGIN_WINDOW_H
