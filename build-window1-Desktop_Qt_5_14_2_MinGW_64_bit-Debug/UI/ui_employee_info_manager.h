/********************************************************************************
** Form generated from reading UI file 'employee_info_manager.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_EMPLOYEE_INFO_MANAGER_H
#define UI_EMPLOYEE_INFO_MANAGER_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>
#include "QVideoWidget"

QT_BEGIN_NAMESPACE

class Ui_EmployeeInfoManager
{
public:
    QAction *actiongeren;
    QWidget *centralwidget;
    QPushButton *pushButtonBacklogin;
    QStackedWidget *stackedWidget;
    QWidget *page_leave;
    QPushButton *pushButton_add_leave_application_tab_row;
    QTableWidget *tableWidget_leave_application;
    QPushButton *pushButton_del_leave_application_tab_row;
    QPushButton *pushButton_submit_leave_application;
    QTableView *tableView_leave_history_record;
    QPushButton *pushButton_leave_quota_quary;
    QPushButton *pushButton_leave_hsitory_query;
    QTableView *tableView_quota_quary_result;
    QWidget *page_self_info_mt;
    QPushButton *pushButton_save_self_info_modify;
    QTableWidget *tableWidget_self_info_modify;
    QVideoWidget *widget_camera_stream;
    QPushButton *pushButton_capture;
    QGraphicsView *graphicsView_modify_figure;
    QWidget *page_3;
    QPushButton *pushButton_add_clock_in_out_row;
    QPushButton *pushButton_save_clock_in_out_table;
    QTableWidget *tableWidget_clock_in_out_table;
    QLabel *imgLabel;
    QTableWidget *tableWidget_vacation_rules;
    QLabel *label;
    QPushButton *pushButton_save_vacation_rules;
    QPushButton *pushButton_self_info_mt_page;
    QPushButton *pushButton_leave_page;

    void setupUi(QMainWindow *EmployeeInfoManager)
    {
        if (EmployeeInfoManager->objectName().isEmpty())
            EmployeeInfoManager->setObjectName(QString::fromUtf8("EmployeeInfoManager"));
        EmployeeInfoManager->resize(800, 480);
        EmployeeInfoManager->setStyleSheet(QString::fromUtf8(""));
        actiongeren = new QAction(EmployeeInfoManager);
        actiongeren->setObjectName(QString::fromUtf8("actiongeren"));
        centralwidget = new QWidget(EmployeeInfoManager);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        pushButtonBacklogin = new QPushButton(centralwidget);
        pushButtonBacklogin->setObjectName(QString::fromUtf8("pushButtonBacklogin"));
        pushButtonBacklogin->setGeometry(QRect(710, 450, 80, 24));
        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName(QString::fromUtf8("stackedWidget"));
        stackedWidget->setGeometry(QRect(-10, 30, 811, 421));
        stackedWidget->setStyleSheet(QString::fromUtf8(""));
        page_leave = new QWidget();
        page_leave->setObjectName(QString::fromUtf8("page_leave"));
        pushButton_add_leave_application_tab_row = new QPushButton(page_leave);
        pushButton_add_leave_application_tab_row->setObjectName(QString::fromUtf8("pushButton_add_leave_application_tab_row"));
        pushButton_add_leave_application_tab_row->setGeometry(QRect(10, 180, 71, 30));
        tableWidget_leave_application = new QTableWidget(page_leave);
        tableWidget_leave_application->setObjectName(QString::fromUtf8("tableWidget_leave_application"));
        tableWidget_leave_application->setGeometry(QRect(10, 0, 801, 181));
        pushButton_del_leave_application_tab_row = new QPushButton(page_leave);
        pushButton_del_leave_application_tab_row->setObjectName(QString::fromUtf8("pushButton_del_leave_application_tab_row"));
        pushButton_del_leave_application_tab_row->setGeometry(QRect(80, 180, 71, 30));
        pushButton_submit_leave_application = new QPushButton(page_leave);
        pushButton_submit_leave_application->setObjectName(QString::fromUtf8("pushButton_submit_leave_application"));
        pushButton_submit_leave_application->setGeometry(QRect(690, 180, 121, 30));
        tableView_leave_history_record = new QTableView(page_leave);
        tableView_leave_history_record->setObjectName(QString::fromUtf8("tableView_leave_history_record"));
        tableView_leave_history_record->setGeometry(QRect(10, 210, 801, 141));
        pushButton_leave_quota_quary = new QPushButton(page_leave);
        pushButton_leave_quota_quary->setObjectName(QString::fromUtf8("pushButton_leave_quota_quary"));
        pushButton_leave_quota_quary->setGeometry(QRect(720, 380, 91, 30));
        pushButton_leave_hsitory_query = new QPushButton(page_leave);
        pushButton_leave_hsitory_query->setObjectName(QString::fromUtf8("pushButton_leave_hsitory_query"));
        pushButton_leave_hsitory_query->setGeometry(QRect(720, 350, 91, 31));
        tableView_quota_quary_result = new QTableView(page_leave);
        tableView_quota_quary_result->setObjectName(QString::fromUtf8("tableView_quota_quary_result"));
        tableView_quota_quary_result->setGeometry(QRect(10, 350, 711, 61));
        stackedWidget->addWidget(page_leave);
        pushButton_del_leave_application_tab_row->raise();
        pushButton_add_leave_application_tab_row->raise();
        tableWidget_leave_application->raise();
        pushButton_submit_leave_application->raise();
        tableView_leave_history_record->raise();
        pushButton_leave_quota_quary->raise();
        pushButton_leave_hsitory_query->raise();
        tableView_quota_quary_result->raise();
        page_self_info_mt = new QWidget();
        page_self_info_mt->setObjectName(QString::fromUtf8("page_self_info_mt"));
        pushButton_save_self_info_modify = new QPushButton(page_self_info_mt);
        pushButton_save_self_info_modify->setObjectName(QString::fromUtf8("pushButton_save_self_info_modify"));
        pushButton_save_self_info_modify->setGeometry(QRect(200, 180, 119, 30));
        tableWidget_self_info_modify = new QTableWidget(page_self_info_mt);
        tableWidget_self_info_modify->setObjectName(QString::fromUtf8("tableWidget_self_info_modify"));
        tableWidget_self_info_modify->setGeometry(QRect(10, 10, 311, 171));
        widget_camera_stream = new QVideoWidget(page_self_info_mt);
        widget_camera_stream->setObjectName(QString::fromUtf8("widget_camera_stream"));
        widget_camera_stream->setGeometry(QRect(360, 10, 311, 211));
        widget_camera_stream->setStyleSheet(QString::fromUtf8("background-color: rgb(85, 170, 127);"));
        pushButton_capture = new QPushButton(page_self_info_mt);
        pushButton_capture->setObjectName(QString::fromUtf8("pushButton_capture"));
        pushButton_capture->setGeometry(QRect(690, 10, 81, 30));
        graphicsView_modify_figure = new QGraphicsView(page_self_info_mt);
        graphicsView_modify_figure->setObjectName(QString::fromUtf8("graphicsView_modify_figure"));
        graphicsView_modify_figure->setGeometry(QRect(360, 240, 211, 131));
        stackedWidget->addWidget(page_self_info_mt);
        page_3 = new QWidget();
        page_3->setObjectName(QString::fromUtf8("page_3"));
        pushButton_add_clock_in_out_row = new QPushButton(page_3);
        pushButton_add_clock_in_out_row->setObjectName(QString::fromUtf8("pushButton_add_clock_in_out_row"));
        pushButton_add_clock_in_out_row->setGeometry(QRect(10, 110, 91, 30));
        pushButton_save_clock_in_out_table = new QPushButton(page_3);
        pushButton_save_clock_in_out_table->setObjectName(QString::fromUtf8("pushButton_save_clock_in_out_table"));
        pushButton_save_clock_in_out_table->setGeometry(QRect(450, 110, 141, 30));
        tableWidget_clock_in_out_table = new QTableWidget(page_3);
        tableWidget_clock_in_out_table->setObjectName(QString::fromUtf8("tableWidget_clock_in_out_table"));
        tableWidget_clock_in_out_table->setGeometry(QRect(10, 40, 581, 71));
        imgLabel = new QLabel(page_3);
        imgLabel->setObjectName(QString::fromUtf8("imgLabel"));
        imgLabel->setGeometry(QRect(10, 10, 201, 21));
        tableWidget_vacation_rules = new QTableWidget(page_3);
        tableWidget_vacation_rules->setObjectName(QString::fromUtf8("tableWidget_vacation_rules"));
        tableWidget_vacation_rules->setGeometry(QRect(10, 200, 321, 71));
        label = new QLabel(page_3);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(10, 170, 141, 21));
        pushButton_save_vacation_rules = new QPushButton(page_3);
        pushButton_save_vacation_rules->setObjectName(QString::fromUtf8("pushButton_save_vacation_rules"));
        pushButton_save_vacation_rules->setGeometry(QRect(200, 270, 131, 30));
        stackedWidget->addWidget(page_3);
        pushButton_self_info_mt_page = new QPushButton(centralwidget);
        pushButton_self_info_mt_page->setObjectName(QString::fromUtf8("pushButton_self_info_mt_page"));
        pushButton_self_info_mt_page->setGeometry(QRect(100, 0, 131, 30));
        pushButton_leave_page = new QPushButton(centralwidget);
        pushButton_leave_page->setObjectName(QString::fromUtf8("pushButton_leave_page"));
        pushButton_leave_page->setGeometry(QRect(0, 0, 101, 30));
        EmployeeInfoManager->setCentralWidget(centralwidget);

        retranslateUi(EmployeeInfoManager);

        stackedWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(EmployeeInfoManager);
    } // setupUi

    void retranslateUi(QMainWindow *EmployeeInfoManager)
    {
        EmployeeInfoManager->setWindowTitle(QCoreApplication::translate("EmployeeInfoManager", "MainWindow", nullptr));
        actiongeren->setText(QCoreApplication::translate("EmployeeInfoManager", "geren", nullptr));
        pushButtonBacklogin->setText(QCoreApplication::translate("EmployeeInfoManager", "\350\277\224\345\233\236", nullptr));
        pushButton_add_leave_application_tab_row->setText(QCoreApplication::translate("EmployeeInfoManager", "\346\267\273\345\212\240\350\241\214", nullptr));
        pushButton_del_leave_application_tab_row->setText(QCoreApplication::translate("EmployeeInfoManager", "\345\210\240\351\231\244\350\241\214", nullptr));
        pushButton_submit_leave_application->setText(QCoreApplication::translate("EmployeeInfoManager", "\346\217\220\344\272\244\350\257\267\345\201\207\345\215\225", nullptr));
        pushButton_leave_quota_quary->setText(QCoreApplication::translate("EmployeeInfoManager", "\351\242\235\345\272\246\346\237\245\350\257\242", nullptr));
        pushButton_leave_hsitory_query->setText(QCoreApplication::translate("EmployeeInfoManager", "\350\257\267\345\201\207\350\256\260\345\275\225", nullptr));
        pushButton_save_self_info_modify->setText(QCoreApplication::translate("EmployeeInfoManager", "\344\277\235\345\255\230\344\277\256\346\224\271", nullptr));
        pushButton_capture->setText(QCoreApplication::translate("EmployeeInfoManager", "\346\213\215\347\205\247", nullptr));
        pushButton_add_clock_in_out_row->setText(QCoreApplication::translate("EmployeeInfoManager", "\346\267\273\345\212\240\350\241\214", nullptr));
        pushButton_save_clock_in_out_table->setText(QCoreApplication::translate("EmployeeInfoManager", "\344\277\235\345\255\230\346\211\223\345\215\241\350\247\204\345\210\231", nullptr));
        imgLabel->setText(QCoreApplication::translate("EmployeeInfoManager", "\346\267\273\345\212\240\346\211\223\345\215\241\350\247\204\345\210\231", nullptr));
        label->setText(QCoreApplication::translate("EmployeeInfoManager", "\350\256\276\347\275\256\345\201\207\346\234\237\350\247\204\345\210\231", nullptr));
        pushButton_save_vacation_rules->setText(QCoreApplication::translate("EmployeeInfoManager", "\344\277\235\345\255\230\345\201\207\346\234\237\350\247\204\345\210\231", nullptr));
        pushButton_self_info_mt_page->setText(QCoreApplication::translate("EmployeeInfoManager", "\344\270\252\344\272\272\344\277\241\346\201\257\347\273\264\346\212\244", nullptr));
        pushButton_leave_page->setText(QCoreApplication::translate("EmployeeInfoManager", "\350\257\267\345\201\207", nullptr));
    } // retranslateUi

};

namespace Ui {
    class EmployeeInfoManager: public Ui_EmployeeInfoManager {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_EMPLOYEE_INFO_MANAGER_H
