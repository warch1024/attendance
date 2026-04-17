#include "logup_dialog.h"
#include "ui_logup_dialog.h"
#include "QMessageBox"
#include "QApplication"
#include "QFile"
#include "QTextStream"
#include "QDebug"
#include "login_window.h"
#include <QCameraInfo>
#include <QCameraImageCapture>
#include <QThread>
#include <QBuffer>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QTcpSocket>
#include <QDateTime>
#include <QUdpSocket>
/*注册页面
*/
LogupDialog::LogupDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::LogupDialog) {
  ui->setupUi(this);
  // 初始化相机下拉框
  init_camera_cb_list(); // 初始化相机下拉框
  this->imageCapture = nullptr; // 初始化图像捕获对象
  this->facePhotoPath = QApplication::applicationDirPath() + "\\figure.jpg"; // 初始化人脸照片路径
  ui->pushButton_takephoto->setEnabled(false);// 禁用拍照按钮，等待用户选择相机后启用
  ui->pushButton_close_camera->setEnabled(false);// 禁用关闭相机按钮，等待用户选择相机后启用
}

LogupDialog::~LogupDialog()
{
    delete ui;
    delete this->camera;    // 摄像头对象
    delete this->imageCapture; // 图像捕获对象
    delete this->logup_figure_scene; // 场景对象
}
//返回登录界面
void LogupDialog::on_pushButton_logup_back_clicked() {
  if (QWidget *parent = QWidget::parentWidget()) {
    parent->show(); // 再显示父窗口
    this->close();  // 先关闭当前窗口
  }
}
//实现get_date_time方法，使用HTTP请求获取网络时间
QDateTime LogupDialog::get_date_time(const QString &Server){//获取网络时间，返回QDateTime对象
    // 默认使用哔哩哔哩作为时间服务器
    QString serverUrl = Server.isEmpty() ? "http://www.bilibili.com" : Server;
    qDebug() << "请求的URL:" << serverUrl;
    
    QNetworkAccessManager manager;
    QNetworkRequest request(serverUrl);
    
    // 发送同步请求
    QNetworkReply *reply = manager.get(request);
    
    // 创建事件循环等待响应
    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();
    
    QDateTime dateTime;
    
    if (reply->error() == QNetworkReply::NoError) {
        qDebug() << "HTTP请求成功";
        // 获取响应头中的日期信息
        QVariant dateHeader = reply->rawHeader("Date");
        if (dateHeader.isValid()) {
            QString dateString = dateHeader.toString();
            qDebug() << "响应头中的Date:" << dateString;
            
            // 尝试多种日期格式解析
            dateTime = QDateTime::fromString(dateString, Qt::RFC2822Date);
            if (!dateTime.isValid()) {
                qDebug() << "格式1解析失败";
                dateTime = QDateTime::currentDateTime();
            }
            // 转换为本地时区
            dateTime.setTimeSpec(Qt::UTC);
            dateTime = dateTime.toLocalTime();
            qDebug() << "解析成功，获取到的网络时间:" << dateTime.toString("yyyy-MM-dd hh:mm:ss");
        } else {
            qDebug() << "响应头中没有Date字段";
            dateTime = QDateTime::currentDateTime();
        }
    } else {
        qDebug() << "HTTP请求错误:" << reply->errorString();
        qDebug() << "错误码:" << reply->error();
        // 出错时返回当前系统时间
        dateTime = QDateTime::currentDateTime();
    }
    reply->deleteLater();
    return dateTime;
}
//提交注册信息按钮
void LogupDialog::on_pushButton_logup_submit_clicked() {
    QString name = ui->lineEdit_logup_uname->text();//获取输入的用户名
    QString password = ui->lineEdit_logup_psw->text();//获取输入的密码
    QString phone_number = ui->lineEdit_logup_phone_number->text();//获取输入的手机号
    // 获取主窗口实例
    MainWindow *mainWindow = qobject_cast<MainWindow*>(parent());
    //将获取雇主人数改为获取雇主人数
    int employer_count = mainWindow->get_employer_count();//获取雇主人数
    QString ID = "E" + QString::number(employer_count + 1);// 生成雇主编号
   //获取时间
    QString hire_time = get_date_time().toString("yyyy-MM-dd hh:mm:ss");//获取网络时间，格式化时间字符串
    qDebug() << "name:" << name << password << phone_number << ID << "hire_time:" << hire_time << this->facePhotoPath;
    if (name.isEmpty() || password.isEmpty() || phone_number.isEmpty() || !this->captured_flag) {
        QMessageBox::warning(this, "警告", "请输入雇主名、密码、手机号并拍摄人脸照片");
        return;
    }
    //捕获照片成功
    this->captured_flag = false;// 重置捕获标志位
    if(password != ui->lineEdit_logup_confirm_psw->text()){
        QMessageBox::warning(this, "警告", "两次输入密码不一致");
        return;
    }
    //将人脸注册到引擎中
    qDebug() << "开始注册人脸";
    int64_t face_id = mainWindow->add_face_to_engine(this->facePhotoPath);
    if(face_id == -1){
        QMessageBox::critical(this, "错误", "人脸注册失败");
        return;
    }
    //将新雇主信息写入数据库，调用主窗口的增加雇主信息函数
    int result = mainWindow ? mainWindow->insert_employer_info(name, password, phone_number, ID, face_id, hire_time,
         this->facePhotoPath) : 0;
    if(result == 1){
        //如果增加成功，提示成功信息
        QMessageBox::information(this, "提示", "雇主注册成功");
        if(this->camera->availability() == QMultimedia::AvailabilityStatus::Available){
            this->camera->stop();
        }
        if(QWidget *parent = QWidget::parentWidget()){
            parent->show(); 
            this->close();
        }
    }
    else{
        //如果增加失败，提示错误信息
        QMessageBox::critical(this, "错误", "雇主注册失败");    
    }
}

void LogupDialog::init_camera_cb_list()
{
    // 获取系统中所有可以使用的摄像头信息
    QList<QCameraInfo> camlist = QCameraInfo::availableCameras();
    // 遍历容器中的所有摄像头信息
    for (int i = 0; i < camlist.size(); i++) {
      qDebug() << "摄像头描述信息是: " << camlist.at(i).description();
      // 在下拉框显示当前摄像头的名称
      ui->comboBox_camera_cb_list->addItem(camlist.at(i).deviceName());
    }
}

    //打开相机
void LogupDialog::on_pushButton_open_camera_clicked()
{
    // 获取下拉框你选择的那个摄像头的设备名字
    QString camname = ui->comboBox_camera_cb_list->currentText();
    // 依据摄像头的设备名称创建摄像头对象
    this->camera = new QCamera(camname.toUtf8(), this);
    this->camera->setViewfinder(ui->widget_camera_display);
    // 启动摄像头
    this->camera->start();
    // 初始化图像捕获对象，连接拍照完成信号到槽函数
    this->imageCapture = new QCameraImageCapture(this->camera, this);
    connect(this->imageCapture, &QCameraImageCapture::imageCaptured, this,
         &LogupDialog::handleImageCaptured);
    // 启用拍照按钮
    ui->pushButton_takephoto->setEnabled(true);
    // 启用关闭相机按钮
    ui->pushButton_close_camera->setEnabled(true);
    ui->pushButton_open_camera->setEnabled(false);// 禁用打开相机按钮，等待用户关闭相机后启用
}
//拍照
void LogupDialog::on_pushButton_takephoto_clicked()
{
    if (!this->imageCapture) {
        QMessageBox::warning(this, "警告", "相机未初始化");
        return;
    }
    // 删除旧照片
    QString photoPath = this->facePhotoPath;
    if (QFile::exists(photoPath)) {
        QFile::remove(photoPath);
    }
    // 拍摄照片（异步操作）
    this->imageCapture->capture(this->facePhotoPath);
}
// 处理拍照完成事件
void LogupDialog::handleImageCaptured(int id, const QImage &preview)
{
    Q_UNUSED(id);
    qDebug() << "logup_dialog 拍照完成";
    // 加载并显示照片
    QPixmap pixmap = QPixmap::fromImage(preview);
    if (pixmap.isNull()) {
        QMessageBox::warning(this, "警告", "无法加载照片");
        return;
    }
    // 显示照片在graphicsView_dis_figure中
    this->logup_figure_scene = new QGraphicsScene(this);
    this->logup_figure_scene->addPixmap(pixmap);
    ui->graphicsView_dis_figure->setScene(this->logup_figure_scene);
    ui->graphicsView_dis_figure->resize(160, 130);
    ui->graphicsView_dis_figure->fitInView(this->logup_figure_scene->itemsBoundingRect(),
     Qt::KeepAspectRatio);
    ui->graphicsView_dis_figure->show();
    this->captured_flag = true;// 标记为已捕获到人脸
    // this->facePhotoPath = QApplication::applicationDirPath() + "\\figure.jpg";
}

    //关闭相机
void LogupDialog::on_pushButton_close_camera_clicked()
{
    // 关闭相机
    this->camera->stop();
    // 释放相机资源
    delete this->camera;
    this->camera = nullptr;
    // 释放图像捕获资源
    delete this->imageCapture;
    this->imageCapture = nullptr;
    // 禁用关闭相机按钮
    ui->pushButton_close_camera->setEnabled(false);
    // 禁用拍照按钮
    ui->pushButton_takephoto->setEnabled(false);
    // 启用打开相机按钮
    ui->pushButton_open_camera->setEnabled(true);
}
