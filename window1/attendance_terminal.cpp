#include "attendance_terminal.h"
#include "FaceEngine.h" //seetaface的头文件
#include <opencv2/opencv.hpp>   //opencv的头文件
#include "imgproc.hpp"
#include "qdebug.h"
#include "qobject.h"
#include "ui_attendance_terminal.h"
#include <QDebug>      //qdebug的头文件
#include <QPainter>

#include <QCameraImageCapture>
#include <QTimer>
#include <QThread>
#include <QDir>

using namespace seeta; // seetaface里面的命名空间
using namespace cv;    // opencv里面的命名空间
// 考勤机界面
AttendanceTerminal::AttendanceTerminal(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::AttendanceTerminal) {
  ui->setupUi(this);

  this->setAttribute(Qt::WA_DeleteOnClose);  // 设置窗口关闭时释放资源
  this->mainWindow = qobject_cast<MainWindow*>(parent);//   获取父窗口的指针
  this->set_camera();
  this->camera_init();
  this->init_face_detector();
  // 初始化定时器
  this->frameTimer = new QTimer(this);
  this->verify_flage = false; // 初始化验证成功标志
  connect(this->frameTimer, &QTimer::timeout, this,     // 连接定时器超时信号到槽函数
    &AttendanceTerminal::handle_frameTimer_timeout);
    this->frameTimer->start(1000); // 1000ms 一帧
    this->verify_flage = true; // 初始化验证成功标志
}

AttendanceTerminal::~AttendanceTerminal() {
  delete ui;
  this->camera->stop();
  this->frameTimer->stop();
  delete this->frameTimer;
  delete this->imageCapture;
  delete this->camera;
  delete this->face_detector;
  qDebug() << "AttendanceTerminal 析构函数调用";
}
// 设置系统摄像头
void AttendanceTerminal::set_camera() {
  // 获取系统中所有可以使用的摄像头信息
  QList<QCameraInfo> camlist = QCameraInfo::availableCameras();
  this->default_camera_description = camlist.at(0).deviceName();
  qDebug() << "默认摄像头描述: " << this->default_camera_description;
}
// 初始化相机
void AttendanceTerminal::camera_init() {
  // 初始化相机
  this->camera = new QCamera(this->default_camera_description.toUtf8(), this);
  this->camera->setViewfinder(ui->widget_camera_video_window); // 显示相机视频
  this->camera->start();                                       // 启动相机
  this->imageCapture = new QCameraImageCapture(this->camera);
}
// 初始化人脸检测器
void AttendanceTerminal::init_face_detector() {
     seeta::ModelSetting FD_model("E:\\yueqian_projects\\Qt_projects\\openCV\\opencv-seetaface-qt-mingw\\SeetaFace\\bin\\model\\fd_2_00.dat", SEETA_DEVICE_AUTO);
    this->face_detector = new seeta::FaceDetector(FD_model);
    qDebug() << "人脸检测器初始化完成";
    this->face_detector->set(seeta::FaceDetector::PROPERTY_VIDEO_STABLE, 1);
}

// 每次定时器超时时执行的代码
void AttendanceTerminal::handle_frameTimer_timeout() {
    if (!this->verify_flage)return;
    // 拍照
    this->verify_flage = false;
    this->imageCapture->capture(QApplication::applicationDirPath() + "\\figure.jpg");// 拍照
    //将图片显示在ui->graphicsView中
    // 等待文件写入完成
    QThread::msleep(10);
    QImage image;
    while (!image.load(QApplication::applicationDirPath() + "\\figure.jpg")) {
        QThread::msleep(5);
    }
    //检测人脸
    QString face_path = QApplication::applicationDirPath() + "\\figure.jpg";
    cv::Mat srcData = imread(face_path.toUtf8().data());//加载人脸图片
    // //把opencv的Mat数据转seetaface数据
    // SeetaImageData seetaData;
    // seetaData.data = srcData.data;
    // seetaData.width = srcData.cols;
    // seetaData.height = srcData.rows;
    // seetaData.channels =  srcData.channels();
    // //检测人脸
    // auto faces = face_detector->detect(seetaData);
    // if (faces.size == 0) {
    //     qDebug() << "未检测到人脸";
    //     this->verify_ok = true;
    //     return;
    // }
    // qDebug() << "检测到人脸，数量: " << faces.size;
    // SeetaImageData queryData;
    // queryData.data = srcData.data;
    // queryData.width = srcData.cols;
    // queryData.height = srcData.rows;
    // queryData.channels =  srcData.channels();
    // 识别人脸
        if (this->mainWindow) {
            qDebug() << "开始验证人脸";
            std::tuple<float, int64_t> result = this->mainWindow->verify_employee_face(srcData);
            qDebug() << "mainwindow的验证人脸相似度: " << std::get<0>(result);
            qDebug() << "mainwindow的验证人脸索引: " << std::get<1>(result);
            if (std::get<1>(result) != -1 && std::get<0>(result) > 0.5) {
                this->record_clock_in_records(std::get<1>(result));
                qDebug() << "验证成功";
            }
            else {
                qDebug() << "验证失败";
            }
        }
    this->verify_flage = true;
}

//返回登陆界面
void AttendanceTerminal::on_pushButton_back_login_clicked(){
if (QWidget *parent = QWidget::parentWidget()) {
        parent->show(); // 再显示父窗口
        this->camera->stop();// 停止相机
        this->frameTimer->stop();// 停止定时器
        this->close();  // 先关闭当前窗口
    }
}
//记录当前员工的打卡记录
void AttendanceTerminal::record_clock_in_records(int64_t face_id){
    this->mainWindow->insert_clock_in_records(face_id);//将此员工的打卡记录插入到数据库中
}
