/********************************************************************************
** Form generated from reading UI file 'logup_dialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGUP_DIALOG_H
#define UI_LOGUP_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include "QVideoWidget"

QT_BEGIN_NAMESPACE

class Ui_LogupDialog
{
public:
    QLineEdit *lineEdit_logup_uname;
    QLineEdit *lineEdit_logup_psw;
    QPushButton *pushButton_logup_submit;
    QPushButton *pushButton_logup_back;
    QLabel *label;
    QLineEdit *lineEdit_logup_confirm_psw;
    QVideoWidget *widget_camera_display;
    QPushButton *pushButton_takephoto;
    QPushButton *pushButton_open_camera;
    QComboBox *comboBox_camera_cb_list;
    QGraphicsView *graphicsView_dis_figure;
    QPushButton *pushButton_close_camera;
    QLineEdit *lineEdit_logup_phone_number;

    void setupUi(QDialog *LogupDialog)
    {
        if (LogupDialog->objectName().isEmpty())
            LogupDialog->setObjectName(QString::fromUtf8("LogupDialog"));
        LogupDialog->resize(724, 322);
        LogupDialog->setStyleSheet(QString::fromUtf8(""));
        lineEdit_logup_uname = new QLineEdit(LogupDialog);
        lineEdit_logup_uname->setObjectName(QString::fromUtf8("lineEdit_logup_uname"));
        lineEdit_logup_uname->setGeometry(QRect(10, 60, 241, 41));
        QFont font;
        font.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font.setPointSize(10);
        lineEdit_logup_uname->setFont(font);
        lineEdit_logup_uname->setMaxLength(10);
        lineEdit_logup_psw = new QLineEdit(LogupDialog);
        lineEdit_logup_psw->setObjectName(QString::fromUtf8("lineEdit_logup_psw"));
        lineEdit_logup_psw->setGeometry(QRect(10, 160, 241, 41));
        lineEdit_logup_psw->setFont(font);
        lineEdit_logup_psw->setMaxLength(19);
        lineEdit_logup_psw->setEchoMode(QLineEdit::Password);
        pushButton_logup_submit = new QPushButton(LogupDialog);
        pushButton_logup_submit->setObjectName(QString::fromUtf8("pushButton_logup_submit"));
        pushButton_logup_submit->setGeometry(QRect(160, 270, 91, 31));
        QFont font1;
        font1.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font1.setPointSize(11);
        pushButton_logup_submit->setFont(font1);
        pushButton_logup_back = new QPushButton(LogupDialog);
        pushButton_logup_back->setObjectName(QString::fromUtf8("pushButton_logup_back"));
        pushButton_logup_back->setGeometry(QRect(10, 270, 91, 31));
        pushButton_logup_back->setFont(font1);
        label = new QLabel(LogupDialog);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(50, 0, 141, 31));
        QFont font2;
        font2.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font2.setPointSize(14);
        font2.setBold(true);
        font2.setWeight(75);
        label->setFont(font2);
        lineEdit_logup_confirm_psw = new QLineEdit(LogupDialog);
        lineEdit_logup_confirm_psw->setObjectName(QString::fromUtf8("lineEdit_logup_confirm_psw"));
        lineEdit_logup_confirm_psw->setGeometry(QRect(10, 220, 241, 41));
        lineEdit_logup_confirm_psw->setFont(font);
        widget_camera_display = new QVideoWidget(LogupDialog);
        widget_camera_display->setObjectName(QString::fromUtf8("widget_camera_display"));
        widget_camera_display->setGeometry(QRect(250, 60, 301, 211));
        widget_camera_display->setStyleSheet(QString::fromUtf8("background-color: rgb(0, 255, 255);"));
        pushButton_takephoto = new QPushButton(LogupDialog);
        pushButton_takephoto->setObjectName(QString::fromUtf8("pushButton_takephoto"));
        pushButton_takephoto->setGeometry(QRect(670, 220, 51, 31));
        pushButton_open_camera = new QPushButton(LogupDialog);
        pushButton_open_camera->setObjectName(QString::fromUtf8("pushButton_open_camera"));
        pushButton_open_camera->setGeometry(QRect(640, 10, 81, 31));
        QFont font3;
        font3.setPointSize(11);
        pushButton_open_camera->setFont(font3);
        comboBox_camera_cb_list = new QComboBox(LogupDialog);
        comboBox_camera_cb_list->setObjectName(QString::fromUtf8("comboBox_camera_cb_list"));
        comboBox_camera_cb_list->setGeometry(QRect(260, 10, 381, 31));
        graphicsView_dis_figure = new QGraphicsView(LogupDialog);
        graphicsView_dis_figure->setObjectName(QString::fromUtf8("graphicsView_dis_figure"));
        graphicsView_dis_figure->setGeometry(QRect(550, 60, 171, 131));
        graphicsView_dis_figure->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        pushButton_close_camera = new QPushButton(LogupDialog);
        pushButton_close_camera->setObjectName(QString::fromUtf8("pushButton_close_camera"));
        pushButton_close_camera->setGeometry(QRect(550, 220, 91, 31));
        QFont font4;
        font4.setPointSize(13);
        pushButton_close_camera->setFont(font4);
        lineEdit_logup_phone_number = new QLineEdit(LogupDialog);
        lineEdit_logup_phone_number->setObjectName(QString::fromUtf8("lineEdit_logup_phone_number"));
        lineEdit_logup_phone_number->setGeometry(QRect(10, 110, 241, 41));
        lineEdit_logup_phone_number->setFont(font1);

        retranslateUi(LogupDialog);

        QMetaObject::connectSlotsByName(LogupDialog);
    } // setupUi

    void retranslateUi(QDialog *LogupDialog)
    {
        LogupDialog->setWindowTitle(QCoreApplication::translate("LogupDialog", "Dialog", nullptr));
        lineEdit_logup_uname->setPlaceholderText(QCoreApplication::translate("LogupDialog", "\350\276\223\345\205\245\346\226\260\347\224\250\346\210\267\345\220\215", nullptr));
        lineEdit_logup_psw->setPlaceholderText(QCoreApplication::translate("LogupDialog", "\350\276\223\345\205\245\346\226\260\345\257\206\347\240\201", nullptr));
        pushButton_logup_submit->setText(QCoreApplication::translate("LogupDialog", "\346\217\220\344\272\244\346\263\250\345\206\214", nullptr));
        pushButton_logup_back->setText(QCoreApplication::translate("LogupDialog", "\350\277\224\345\233\236\347\231\273\345\275\225", nullptr));
        label->setText(QCoreApplication::translate("LogupDialog", "\350\276\223\345\205\245\346\263\250\345\206\214\344\277\241\346\201\257", nullptr));
        lineEdit_logup_confirm_psw->setPlaceholderText(QCoreApplication::translate("LogupDialog", "\345\206\215\346\254\241\350\276\223\345\205\245\345\257\206\347\240\201", nullptr));
        pushButton_takephoto->setText(QCoreApplication::translate("LogupDialog", "\346\213\215\347\205\247", nullptr));
        pushButton_open_camera->setText(QCoreApplication::translate("LogupDialog", "\346\211\223\345\274\200\347\233\270\346\234\272", nullptr));
        pushButton_close_camera->setText(QCoreApplication::translate("LogupDialog", "\345\205\263\351\227\255\347\233\270\346\234\272", nullptr));
        lineEdit_logup_phone_number->setPlaceholderText(QCoreApplication::translate("LogupDialog", "\350\276\223\345\205\245\346\211\213\346\234\272\345\217\267", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LogupDialog: public Ui_LogupDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGUP_DIALOG_H
