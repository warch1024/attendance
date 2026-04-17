#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "qjsonobject.h"
#include "qobjectdefs.h"
#include <QMainWindow>
#include <QTime>
#include <QPushButton>
#include <QSqlDatabase>
#include <QMessageBox>
#include "FaceEngine.h" //seetaface的头文件
#include <cstdint>
#include <opencv2/opencv.hpp> //opencv的头文件
#include <QDebug> //qdebug的头文件
#include "tcp_communication_window.h" //tcp_communication_window窗口的头文件


using namespace seeta;  //seetaface里面的命名空间
using namespace  cv;  //opencv里面的命名空间



QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }  // 前向声明Ui::MainWindow类
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    QSqlDatabase employee_info_db;// 数据库对象员工信息
    int insert_employee_info(QString name, QString password, QString phone_number, QString ID, int64_t face_id,
         QString hire_time, QString facePhotoPath);   //增加员工信息在数据库中
    int get_employee_count();  //获取员工信息在数据库中的人数
    int add_face_to_engine(QString face_photo_path);  // 新增一个添加人脸到引擎函数
    std::tuple<float, int64_t> verify_employee_face(cv::Mat face_mat);  // 新增一个验证员工人脸函数
    void insert_clock_in_records(int64_t face_id);  // 记录单个员工打卡记录
    QDateTime get_date_time(const QString &Server = "http://www.bilibili.com");  // 新增一个获取网络时间函数
    void read_clock_in_out_table();  // 新增一个读取打卡时间点表格函数
    // 接口，将员工请假单存入数据库中,存入暂未批准的请假记录表格中，待批准
    void insert_leave_records(QString logined_ID, QJsonObject leave_record, QString flage);//将员工请假单存入数据库中,存入暂未批准的请假记录表格中，待批准
    QJsonObject query_leave_records(QString logined_ID);//查询员工请假记录
    QDateTime get_hire_time(QString logined_ID);//获取当前登录员工的入职时间
private slots:  //新增一个槽函数


    void switchpushButton_clicked();

    void on_pushButton_login_clicked();

    void on_pushButton_logup_clicked();
    void timer1_timeout();

    void on_pbt_open_tcp_cw_clicked();
    void on_pushButton_open_camera_clicked();

    void on_pushButton_open_book_manager_clicked();

    void on_pushButton_open_attendance_clicked();

private:
    Ui::MainWindow *ui;
    QPushButton *eyeButton ;  // 定义一个按钮指针
    void init_eyeicon();  // 新增一个初始化眼睛图标函数
    void init_db();  // 新增一个初始化数据库连接函数
    
    void init_face_engine();  // 新增一个初始化opencv引擎函数
    FaceEngine *face_engin;  // 定义一个opencv引擎引擎指针
    tcp_communication_window *tcp_server;  // 定义一个tcp_communication_window窗口指针
    // 存储打卡时间的数据结构
    struct ClockTime {
        QTime clockIn;  // 上班打卡时间
        QTime clockOut; // 下班打卡时间
    };
    QList<ClockTime> clockTimeList;  // 存储多个打卡时间点
};
#endif // MAINWINDOW_H
