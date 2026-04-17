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
    int insert_employer_info(QString name, QString password, QString phone_number, QString ID, int64_t face_id,
         QString hire_time, QString facePhotoPath);   //增加雇主信息在数据库中
    int get_employer_count();  //获取雇主_employer_info(QString name, QString password, QString_count();  //获取雇主信息在数据库中的人数
    int add_face_to_engine(QString face_photo_path);  // 新增一个添加人脸到引擎函数
    std::tuple<float, int64_t> verify_employer_face(cv::Mat face_mat);  // 新增一个验证雇主人脸函数
    QDateTime get_date_time(const QString &Server = "http://www.bilibili.com");  // 新增一个获取网络时间函数
    QDateTime get_hire_time(QString logined_ID);//获取当前登录员工的入职时间
private slots:  //新增一个槽函数


    void switchpushButton_clicked();

    void on_pushButton_login_clicked();

    void on_pushButton_logup_clicked();

    void on_pbt_open_tcp_cw_clicked();

private:
    Ui::MainWindow *ui;
    QPushButton *eyeButton ;  // 定义一个按钮指针
    void init_eyeicon();  // 新增一个初始化眼睛图标函数
    void init_db();  // 新增一个初始化数据库连接函数
    QSqlDatabase employer_info_db;// 数据库对象雇主信息
    void init_face_engine();  // 新增一个初始化opencv引擎函数
    FaceEngine *face_engin;  // 定义一个opencv引擎引擎指针
};
#endif // MAINWINDOW_H
