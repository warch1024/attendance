#ifndef SECOND_WINDOW_H
#define SECOND_WINDOW_H

#include <QMainWindow>
#include <QTimer> // 包含定时器头文件
#include <QListWidgetItem> // 包含列表项部件头文件
#include <QVector> // 包含向量头文件
#include <QTimeEdit> // 包含时间编辑部件头文件      
#include <QButtonGroup> // 包含按钮组头文件
#include<QTextEdit> // 包含文本编辑部件头文件
#include<QTableWidget> // 包含表格部件头文件
#include "login_window.h" // 包含主窗口部件头文件
#include<QSettings>
#include<QCamera>
#include<QCameraInfo>
#include<QImage>
#include<QPixmap>
#include<QCameraImageCapture>

namespace Ui {  // 前向声明Ui::EmployeeInfoManager类
class EmployeeInfoManager;
}

class EmployeeInfoManager : public QMainWindow //普通窗口类
{
    Q_OBJECT

public:
    explicit EmployeeInfoManager(QWidget *parent = nullptr, QString logined_ID = QString());
    // 构造函数
    ~EmployeeInfoManager();

private slots:

    void on_pushButtonBacklogin_clicked();

    void on_pushButton_save_clock_in_out_table_clicked();

    void on_pushButton_add_clock_in_out_row_clicked(); // 添加上班打卡时间点和下班打卡时间点的表格行的槽函数

    void on_pushButton_add_leave_application_tab_row_clicked(); // 添加请假申请的表格行的槽函数

    void on_pushButton_del_leave_application_tab_row_clicked();

    void on_pushButton_leave_hsitory_query_clicked();

    void on_pushButton_leave_quota_quary_clicked();

    void on_pushButton_submit_leave_application_clicked();

    void on_pushButton_save_vacation_rules_clicked();

    void on_pushButton_save_self_info_modify_clicked();

    void on_pushButton_self_info_mt_page_clicked();

    void on_pushButton_leave_page_clicked();

    void on_pushButton_capture_clicked(); // 拍照按钮

private:
    Ui::EmployeeInfoManager *ui;
    MainWindow *mainWindow;// fu窗口指针
    QTimer *timer1; // 定时器指针，用于定时器事件响应
    void init_clock_in_out_table();
    void init_leave_application_table(); // 初始化请假申请表格
    void init_mutex_button(); // 初始化互斥按钮，切换stackwidget
    QButtonGroup *switch_page_btnGroup; // 互斥按钮组，用于切换stackwidget
    QString logined_ID; // 登录员工的ID
    void init_vacation_rules_table(); // 初始化年假规则表格
    void init_camera(); // 初始化相机
    std::pair<int, QTime> parse_leave_work_time(QDateTime leave_time, QDateTime back_date, const QSettings& clock_in_out_config);//解析请假时间，计算请假时长（排除周六日）
    
    // 相机相关成员变量
    QCamera *camera; // 相机对象
    QCameraImageCapture *imageCapture; // 图像捕获对象
    QPixmap capturedPhoto; // 捕获的照片
};
// 自定义文本编辑控件，支持点击时膨胀
class ExpandingTextEdit : public QTextEdit {
    Q_OBJECT
public:
    ExpandingTextEdit(QWidget *parent = nullptr) : QTextEdit(parent) {
        setFixedHeight(lineHeight); // 初始高度
        setMinimumHeight(lineHeight);
        setMaximumHeight(lineHeight);
        setLineWrapMode(QTextEdit::WidgetWidth);
        setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    }

    // 设置所在的表格和行号
    void setTableWidget(QTableWidget *table, int row) {
        m_table = table;
        m_row = row;
    }

protected:
    int lineHeight = 36;
    void focusInEvent(QFocusEvent *event) override {
        // 获得焦点时，增大高度
        setFixedHeight(lineHeight*4);
        setMinimumHeight(lineHeight*4);
        setMaximumHeight(lineHeight*4);
        
        // 调整表格行高度
        if (m_table) {
            m_table->setRowHeight(m_row, lineHeight*4);
        }
        
        raise();// 提升到最前面，避免被其他控件遮挡
        QTextEdit::focusInEvent(event);
    }

    void focusOutEvent(QFocusEvent *event) override {
        // 失去焦点时，恢复初始高度
        setFixedHeight(lineHeight);
        setMinimumHeight(lineHeight);
        setMaximumHeight(lineHeight);
        
        // 恢复表格行高度
        if (m_table) {
            m_table->setRowHeight(m_row, lineHeight);
        }
        
        QTextEdit::focusOutEvent(event);
    }

private:
    QTableWidget *m_table = nullptr; // 所在的表格
    int m_row = -1; // 所在的行号
};
#endif // SECOND_WINDOW_H
