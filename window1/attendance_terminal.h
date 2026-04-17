#ifndef ATTENDANCETERMINAL_H
#define ATTENDANCETERMINAL_H

#include <QMainWindow>
#include <QCameraInfo>
#include <QCameraImageCapture>
#include <QTimer>
#include <QImage>
#include "FaceEngine.h"
#include <opencv2/opencv.hpp>
#include <QGraphicsScene>
#include "seeta/FaceDetector.h"
#include "login_window.h"
// using namespace cv;
namespace Ui {
class AttendanceTerminal;
}

class AttendanceTerminal : public QMainWindow
{
    Q_OBJECT

public:
    explicit AttendanceTerminal(QWidget *parent = nullptr);
    ~AttendanceTerminal();

private slots:
    void handle_frameTimer_timeout();// 处理定时器超时事件的槽函数
    // void handle_ImageCaptured(int id, const QImage &preview);// 处理拍照完成事件的槽函数

    void on_pushButton_back_login_clicked();

private:
    Ui::AttendanceTerminal *ui;
    QCamera *camera;
    QCameraImageCapture *imageCapture;
    bool verify_flage;
    bool camera_ready; // 相机就绪标志
    QTimer *frameTimer;
    void set_camera();
    void camera_init();
    void init_face_detector();
    void record_clock_in_records(int64_t face_id);
    QString default_camera_description;
    seeta::FaceDetector *face_detector;
    MainWindow *mainWindow;
};

#endif // ATTENDANCETERMINAL_H
