#include "login_window.h"
#include "QFile"
#include <QMessageBox>
#include "logup_dialog.h"
#include "qjsonarray.h"
#include "qjsondocument.h"
#include "qjsonobject.h"
#include "qobject.h"
#include "tcp_communication_window.h"
#include "ui_login_window.h"
#include "FaceEngine.h" //seetaface的头文件
#include <cstdint>
#include <QSqlQuery>
#include <opencv2/opencv.hpp> //opencv的头文件
#include <QDebug> //qdebug的头文件
#include <tuple>
#include "QDateTime"
#include "QNetworkAccessManager"
#include "QNetworkReply"
#include "QUrl"
#include "QJsonDocument"
#include "QJsonArray"
#include <QSettings>
#include <QJsonObject>
#include<QJsonDocument>
#include <QSqlError> // 必须加！否则编译器不认识QSqlError的完整定义

using namespace seeta;  //seetaface里面的命名空间
using namespace  cv;  //opencv里面的命名空间

/*
每个窗口都有一个ui对象和一个窗口对象
ui对象负责管理窗口中的控件和布局，提供了访问和操作这些控件的接口。
窗口对象负责管理窗口的生命周期和行为，处理用户交互事件，并与ui对象进行通信以更新界面。
在MainWindow类中，ui对象是通过new
Ui::MainWindow()创建的，并在构造函数中调用setupUi()方法初始化ui对象。

*/
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), face_engin(nullptr) {
  ui->setupUi(this);
  this->init_eyeicon(); // 初始化眼睛图标
  this->init_db(); // 初始化数据库连接
  this->init_face_engine(); // 初始化opencv引擎引擎
}
//析构函数
MainWindow::~MainWindow() {
    delete ui;
    delete eyeButton;
    if (this->face_engin) {
        delete this->face_engin;
        this->face_engin = nullptr;
    }
  } // 析构函数中删除ui对象和定时器对象
  //实现get_date_time方法，使用HTTP请求获取网络时间
  QDateTime MainWindow::get_date_time(const QString &Server){//获取网络时间，返回QDateTime对象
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
//初始化数据库连接
void MainWindow::init_db(){ // 初始化数据库连接
    this->employer_info_db = QSqlDatabase::addDatabase("QSQLITE");
    this->employer_info_db.setDatabaseName(QApplication::applicationDirPath() + "/employer_info.db");//设置数据库文件路径
    if (!this->employer_info_db.open()) {//如果数据库连接失败
        QMessageBox::critical(this, "错误", "数据库连接失败");
        return;
    }
  // 创建雇主信息表格
  QSqlQuery query(this->employer_info_db);
  // 执行SQL语句,雇主信息：姓名、密码、手机号、雇主编号、入职时间、人脸照片的字节数组表格名称employer_info
  bool ret = query.exec("create table if not exists employer_info (name text, password "
                   "text, phone_number text, ID text, face_id text,  hire_time text, face_photo BLOB);");//执行SQL语句
  if (!ret) {
    qDebug() << "新建雇主信息表格失败了";
    return;
  }
}
//初始化opencv人脸引擎
void MainWindow::init_face_engine(){ // 初始化opencv引擎
    // 第一步：创建人脸识别引擎对象并初始化
    //初始化人脸引擎，参数对应三个模型 ModelSetting是SeetaModelSetting的子类
    ModelSetting FD_model("E:\\yueqian_projects\\Qt_projects\\openCV\\opencv-seetaface-qt-mingw\\SeetaFace\\"
        "bin\\model\\fd_2_00.dat",SEETA_DEVICE_AUTO);
    ModelSetting FR_model("E:\\yueqian_projects\\Qt_projects\\openCV\\opencv-seetaface-qt-mingw\\SeetaFace\\"
        "bin\\model\\fr_2_10.dat",SEETA_DEVICE_AUTO);
    ModelSetting PD_model("E:\\yueqian_projects\\Qt_projects\\openCV\\opencv-seetaface-qt-mingw\\SeetaFace\\"
        "bin\\model\\pd_2_00_pts5.dat",SEETA_DEVICE_AUTO);
    //新建人脸引擎对象
    this->face_engin = new FaceEngine(FD_model, PD_model, FR_model);
    if (!this->face_engin) {
        qDebug() << "错误：FaceEngine创建失败";
        return;
    }
    qDebug() << "FaceEngine创建成功";
    
    // 从数据库中读取雇主人脸照片并注册到引擎
    QSqlQuery query(this->employer_info_db);
    query.prepare("SELECT ID, face_photo FROM employer_info");//检索所有雇主的ID和雇主人脸照片
    if (query.exec()) {
        while (query.next()) {
            QString ID = query.value(0).toString();
            // 从数据库读取 BLOB
            QByteArray face_photo = query.value(1).toByteArray();
            // 转换为 std::vector<uchar>
            std::vector<uchar> face_data(face_photo.begin(), face_photo.end());
            // 2. 解码为 Mat（支持 JPG/PNG/BMP 所有格式）
            cv::Mat face_mat = cv::imdecode(cv::InputArray(face_data), cv::IMREAD_COLOR);
            if (!face_mat.empty()) {
                //把opencv的Mat数据转seetaface数据
                SeetaImageData seeta_face;
                seeta_face.data = face_mat.data;
                seeta_face.width = face_mat.cols;
                seeta_face.height = face_mat.rows;
                seeta_face.channels =  face_mat.channels();
                int64_t face_id = this->face_engin->Register(seeta_face);
                if(face_id == -1){
                    qDebug() << "注册人脸失败了";
                }
                else{
                    // 更新员工的face_id
                    QSqlQuery update_query(this->employer_info_db);
                    update_query.prepare("UPDATE employer_info SET face_id = ? WHERE ID = ?");
                    update_query.bindValue(0, QString::number(face_id));
                    update_query.bindValue(1, ID);
                    if(update_query.exec()){
                        qDebug() << "更新雇主face_id成功了";
                    }
                    else{
                        qDebug() << "更新雇主face_id失败了";
                    }
                }
            }
        }
    }
}
//接口，将注册的管理员信息增加到数据库中
int MainWindow::insert_employer_info(QString name, QString password, QString phone_number, QString ID, int64_t face_id,
     QString hire_time, QString facePhotoPath) // 增加雇主信息在数据库中
{
    int result = 0; //增加失败返回0，增加成功返回1，用户名已存在返回-1
    QSqlQuery query(this->employer_info_db);//创建查询对象
    //加载人脸照片数据
    QFile face_file(facePhotoPath); // 打开人脸照片文件
    if (!face_file.open(QIODevice::ReadOnly)||!QFile::exists(facePhotoPath)) {
        QMessageBox::warning(this, "警告", "人脸照片文件或路径不存在");
        return 0;
    }
    QByteArray facePhotoData = face_file.readAll(); // 读取人脸照片数据
    face_file.close(); // 关闭文件
    //允许重复用户名
    query.prepare("INSERT INTO employer_info (name, password, phone_number, ID, face_id, hire_time, face_photo)"
            "VALUES (?, ?, ?, ?, ?, ?, ?)");//准备SQL语句
    query.bindValue(0, name);//绑定用户名参数
    query.bindValue(1, password);//绑定密码参数
    query.bindValue(2, phone_number);//绑定手机号参数
    query.bindValue(3, ID);//绑定雇主编号参数
    query.bindValue(4, QString::number(face_id));//绑定人脸ID参数
    query.bindValue(5, hire_time);//绑定入职时间参数
    query.bindValue(6, facePhotoData);//绑定人脸照片参数
    if (query.exec()) {//执行SQL语句
        qDebug() << "增加雇主信息成功了";
        qDebug() << "增加的雇主信息：" << name << password << phone_number << ID<< face_id << hire_time;
        result = 1;    //增加成功
    } else {
        qDebug() << "增加雇主信息失败了";
        }
    //1. 新建此雇主的打卡记录表格到数据库中，名字：E1_clock_in_out_records
    if (result == 1) {
        QSqlQuery query2(this->employer_info_db);//创建查询对象 迟到早退
        QString prepare_sql = QString("create table if not exists %1_clock_in_out_records "
            "(employer_ID text, name text, clock_in_time text, late_time text, clock_out_time text, early_time text);").arg(ID);//准备SQL语句
        if (!query2.exec(prepare_sql)) {
            qDebug() << "新建雇主打卡记录表格失败了";
            result = 0;
        }
        else{
            qDebug() << "新建雇主打卡记录表格成功了"<<ID << QString("%1_clock_in_out_records").arg(ID);
        }
        //2. 新建此雇主的请假记录表格到数据库中，名字：E1_leave_records
        QSqlQuery query3(this->employer_info_db);//创建查询对象 请假
        QString prepare_sql2 = QString("create table if not exists %1_leave_records (employer_ID text, name text,"
             "leave_type text, leave_date text, leave_time text, cancel_date text, cancel_time text, leave_reason text);")
             .arg(ID);//准备SQL语句
        if (!query3.exec(prepare_sql2)) {
            qDebug() << "新建雇主请假记录表格失败了";
            result = 0;
        }
        else{
            qDebug() << "新建雇主请假记录表格成功了"<<ID << QString("%1_leave_records").arg(ID);
        }
    }
    return result;
}


//接口，获取雇主信息在数据库中的人数
int MainWindow::get_employer_count(){
    int count = 0;
    QSqlQuery query(this->employer_info_db);//创建查询对象
    query.prepare("SELECT COUNT(*) FROM employer_info");//准备SQL语句
    if (query.exec()) {//执行SQL语句
        if (query.next()) {//如果有记录
            count = query.value(0).toInt();//获取记录数
        }
    }
    else{
        qDebug() << "获取雇主人数失败了";
    }
    return count;
}
//接口，获取当前登录雇主的入职时间
QDateTime MainWindow::get_hire_time(QString logined_ID){
    QDateTime hire_time = QDateTime();
    QSqlQuery query(this->employer_info_db);//创建查询对象
    query.prepare("SELECT hire_time FROM employer_info WHERE ID = ?");//根据雇主ID查询入职时间
    query.bindValue(0, logined_ID);//添加雇主ID条件
    if (query.exec()) {//执行SQL语句
        if (query.next()) {//如果有记录
            hire_time = query.value(0).toDateTime();//获取入职时间
        }
        qDebug() << "获取雇主入职时间成功了"<<logined_ID << hire_time;
    }
    else{
        qDebug() << "获取雇主入职时间失败了";
    }
    return hire_time;
}

//接口，将注册的雇主照片增加到opencv人脸引擎中
int MainWindow::add_face_to_engine(QString face_photo_path){
    // 加载图像
    cv::Mat face_photo_data = imread(face_photo_path.toUtf8().data());
    if (face_photo_data.empty()) {
        qDebug() << "错误：无法加载人脸照片";
        return -1;
    }
    else{
        qDebug() << "加载人脸照片成功";
        qDebug() << "人脸照片尺寸: " << face_photo_data.cols << "x" << face_photo_data.rows;
    }
    //把opencv的Mat数据转seetaface数据
    SeetaImageData seeta_face;
    seeta_face.data = face_photo_data.data;
    seeta_face.width = face_photo_data.cols;
    seeta_face.height = face_photo_data.rows;
    seeta_face.channels =  face_photo_data.channels();
    if (seeta_face.data == nullptr || seeta_face.width == 0 || seeta_face.height == 0 || seeta_face.channels == 0) {
        qDebug() << "错误：无法加载人脸照片";
        return -1;
    }
    else{
        qDebug() << "人脸照片数据转换成功";
    }
    // 注册人脸到引擎中
    qDebug() << "开始注册人脸";
    if (this->face_engin == nullptr) {
        qDebug() << "错误：face_engin未初始化";
        return -1;
    }
    return this->face_engin->Register(seeta_face);  // 注册人脸,返回face_id或-1表示失败
}
//接口，验证雇主人脸
std::tuple<float, int64_t> MainWindow::verify_employer_face(cv::Mat face_mat){
    // 检查face_engin是否初始化
    if (!this->face_engin) {
        qDebug() << "错误：face_engin未初始化";
        return std::make_tuple(0.0f, -1);
    }
    
    // 检查输入图像是否有效
    if (face_mat.empty()) {
        qDebug() << "错误：输入图像为空";
        return std::make_tuple(0.0f, -1);
    }
    
    //把opencv的Mat数据转seetaface数据
    SeetaImageData seeta_face;
    seeta_face.data = face_mat.data;
    seeta_face.width = face_mat.cols;
    seeta_face.height = face_mat.rows;
    seeta_face.channels = face_mat.channels();    
    int64_t index = -1;
    float similarity = 0.0f;
    
    try {
        qDebug() << "开始验证人脸mainWindow";
        int ret = this->face_engin->QueryTop(seeta_face, 1, &index, &similarity);
        if(ret < 0) {
            qDebug() << "识别失败，返回码: " << ret;
        } else {
            qDebug() << "识别成功，id为：" << index << " 相似度为：" << similarity;
        }
    } catch (const std::exception& e) {
        qDebug() << "QueryTop异常: " << e.what();
        similarity = 0.0f;
    } catch (...) {
        qDebug() << "QueryTop未知异常";
        similarity = 0.0f;
    }
    
    return std::make_tuple(similarity, index);
}

void MainWindow::init_eyeicon(){ // 初始化眼睛图标
    // 创建带有图标和文本的按钮
    QIcon eyeIcon(":/new/prefix1/resources/o_eye.png"); // 假设有一个眼睛图标资源
    MainWindow::eyeButton = new QPushButton(eyeIcon, tr(""), this);
    int iconSize = ui->pswlineEdit->height();
    eyeButton->resize(QSize(iconSize, iconSize)); // 设置按钮大小为45x45像素，与图标大小一致
    eyeButton->setIconSize(QSize(iconSize, iconSize)); // 设置图标大小为45x45像素，与按钮大小一致
    // 将按钮放在密码输入框的右边，并与密码输入框垂直对齐
    eyeButton->move(ui->pswlineEdit->x() + ui->pswlineEdit->width(), ui->pswlineEdit->y() );
    // 偏设图标大小为45x45像素，按钮大小为45x45像素，图标居中显示
    // 连接按钮点击信号到槽函数
    connect(eyeButton, &QPushButton::clicked, this,
            &MainWindow::switchpushButton_clicked);
}

void MainWindow::switchpushButton_clicked() // 切换密码显示模式的槽函数
{
  if (ui->pswlineEdit->echoMode() == QLineEdit::Password) {
    ui->pswlineEdit->setEchoMode(QLineEdit::Normal); // 切换到显示文字模式
    QIcon eyeIcon(":/new/prefix1/resources/o_eye.png");
    this->eyeButton->setIcon(eyeIcon);
  } else {
    ui->pswlineEdit->setEchoMode(QLineEdit::Password); // 切换到密码模式隐藏输入
    QIcon eyeIcon(":/new/prefix1/resources/c_eye.png");
    this->eyeButton->setIcon(eyeIcon);
  }
}

void MainWindow::on_pushButton_login_clicked() // 跳转到员工管理界面
{
    //获取员工手机号和密码
    QString phone_number = ui->lineEdit->text();
    QString password = ui->pswlineEdit->text();
    //判断员工手机号和密码是否为空
    if(phone_number.isEmpty() || password.isEmpty()){
        QMessageBox::warning(this, "警告", "请输入员工手机号和密码");
        return;
    }
    //查询数据库中是否有该员工手机号的记录
    QSqlQuery query(this->employer_info_db);//创建查询对象
    query.prepare("SELECT * FROM employer_info WHERE phone_number = ?");//准备SQL语句
    //查询结果包含 姓名、密码、手机号、ID、入职时间、人脸照片的字节数组
    query.bindValue(0, phone_number);//绑定员工手机号参数
    if (query.exec()) {//执行SQL语句
        if (query.next()) {//如果根据手机号查询到记录
            if (query.value(1).toString() == password && !query.value(3).toString().isEmpty()) {//如果密码正确
                tcp_communication_window * server_window = new tcp_communication_window(this);//继承背景并传递员工ID
                server_window->show();//显示管理员窗口
                this->hide();//关闭登录界面
                return;
            } else {
                QMessageBox::warning(this, "警告", "密码错误");
                return;
            }
        } else {
            QMessageBox::warning(this, "警告", "员工名不存在");
            return;
        }
    } else {
        qDebug() << "查询数据库失败了";
    }
}
//注册按钮触发槽函数
void MainWindow::on_pushButton_logup_clicked() // 注册按钮触发槽函数
{
  LogupDialog *dialog_logup = new LogupDialog(this); // 创建注册对话框实例
  dialog_logup->show();                          // 显示注册对话框
  this->hide();
}

void MainWindow::on_pbt_open_tcp_cw_clicked() { // 打开tcp通信窗口
  tcp_communication_window *tcp_cw1 = new tcp_communication_window(this);
  tcp_cw1->show();
  this->hide();
}


