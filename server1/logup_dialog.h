#ifndef DIALOGLOGUP_H
#define DIALOGLOGUP_H

#include <QDialog>
#include <QCamera>
#include <QCameraImageCapture>
#include <QGraphicsScene>
#include <QBuffer>
#include <QCoreApplication>
#include <QUdpSocket>
#include <QDateTime>
#include <QDebug>
#include <QTimer>

namespace Ui {
class LogupDialog;
}

class LogupDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LogupDialog(QWidget *parent = nullptr);
    ~LogupDialog();
    QDateTime get_date_time(const QString &Server = "http://www.bilibili.com");//获取网络时间，返回QDateTime对象

private slots:
    void on_pushButton_logup_back_clicked();

    void on_pushButton_logup_submit_clicked();

    void on_pushButton_open_camera_clicked();

    void on_pushButton_takephoto_clicked();

    void handleImageCaptured(int id, const QImage &preview);  // 处理拍照完成信号

    void on_pushButton_close_camera_clicked();


private:
    Ui::LogupDialog *ui;
    QCamera *camera;    // 摄像头对象
    QCameraImageCapture *imageCapture; // 图像捕获对象
    void init_camera_cb_list(); // 初始化相机下拉框
    bool captured_flag; // 新增一个标志位，用于判断是否捕获到人脸
    QGraphicsScene *logup_figure_scene; // 场景对象
    QString facePhotoPath; // 人脸照片的路径字符串
};


#endif // DIALOGLOGUP_H
