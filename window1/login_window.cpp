#include "login_window.h"
#include <QFile>
#include <QMessageBox>
#include "logup_dialog.h"
#include "qjsonarray.h"
#include "qjsondocument.h"
#include "qjsonobject.h"
#include "qobject.h"
#include "tcp_communication_window.h"
#include "employee_info_manager.h"
#include "ui_login_window.h"
#include "FaceEngine.h" //seetaface的头文件
#include <cstdint>
#include <opencv2/opencv.hpp> //opencv的头文件
#include <QDebug> //qdebug的头文件
#include <tuple>
#include "attendance_terminal.h" //考勤终端的头文件
#include <QDateTime>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QUrl>
#include <QJsonDocument>
#include <QJsonArray>
#include <QSettings>
#include <QJsonObject>
#include<QJsonDocument>
#include <QSqlError> // 必须加！否则编译器不认识QSqlError的完整定义
#include<QSqlQuery>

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
  this->read_clock_in_out_table(); // 读取打卡时间点表格
  this->tcp_server = new tcp_communication_window(this); // 创建tcp_communication_window窗口
//   this->tcp_server->show(); // 不显示tcp_communication_window窗口
}
//析构函数
MainWindow::~MainWindow() {
    delete ui;
    delete this->tcp_server;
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
    this->employee_info_db = QSqlDatabase::addDatabase("QSQLITE");
    this->employee_info_db.setDatabaseName(QApplication::applicationDirPath() + "/employee_info.db");//设置数据库文件路径
    if (!this->employee_info_db.open()) {//如果数据库连接失败
        QMessageBox::critical(this, "错误", "数据库连接失败");
        return;
    }
  // 创建员工信息表格
  QSqlQuery query(this->employee_info_db);
  // 执行SQL语句,员工信息：姓名、密码、手机号、员工编号、入职时间、人脸照片的字节数组表格名称employee_info
  bool ret = query.exec("create table if not exists employee_info (name text, password "
                   "text, phone_number text, ID text, face_id text,  hire_time text, face_photo BLOB);");//执行SQL语句
  if (!ret) {
    qDebug() << "新建员工信息表格失败了";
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
    
    // 从数据库中读取员工人脸照片并注册到引擎
    QSqlQuery query(this->employee_info_db);
    query.prepare("SELECT ID, face_photo FROM employee_info");//检索所有员工的ID和人脸照片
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
                    QSqlQuery update_query(this->employee_info_db);
                    update_query.prepare("UPDATE employee_info SET face_id = ? WHERE ID = ?");
                    update_query.bindValue(0, QString::number(face_id));
                    update_query.bindValue(1, ID);
                    if(update_query.exec()){
                        qDebug() << "更新员工face_id成功了";
                    }
                    else{
                        qDebug() << "更新员工face_id失败了";
                    }
                }
            }
        }
    }
}
//接口，将注册的员工信息增加到数据库中
int MainWindow::insert_employee_info(QString name, QString password, QString phone_number, QString ID, int64_t face_id,
     QString hire_time, QString facePhotoPath) // 增加员工信息在数据库中
{
    int result = 0; //增加失败返回0，增加成功返回1，用户名已存在返回-1
    QSqlQuery query(this->employee_info_db);//创建查询对象
    //加载人脸照片数据
    QFile face_file(facePhotoPath); // 打开人脸照片文件
    if (!face_file.open(QIODevice::ReadOnly)||!QFile::exists(facePhotoPath)) {
        QMessageBox::warning(this, "警告", "人脸照片文件或路径不存在");
        return 0;
    }
    QByteArray facePhotoData = face_file.readAll(); // 读取人脸照片数据
    face_file.close(); // 关闭文件
    //允许重复用户名
    query.prepare("INSERT INTO employee_info (name, password, phone_number, ID, face_id, hire_time, face_photo)"
            "VALUES (?, ?, ?, ?, ?, ?, ?)");//准备SQL语句
    query.bindValue(0, name);//绑定用户名参数
    query.bindValue(1, password);//绑定密码参数
    query.bindValue(2, phone_number);//绑定手机号参数
    query.bindValue(3, ID);//绑定员工编号参数
    query.bindValue(4, QString::number(face_id));//绑定人脸ID参数
    query.bindValue(5, hire_time);//绑定入职时间参数
    query.bindValue(6, facePhotoData);//绑定人脸照片参数
    if (query.exec()) {//执行SQL语句
        qDebug() << "增加员工信息成功了";
        qDebug() << "增加的员工信息：" << name << password << phone_number << ID<< face_id << hire_time;
        result = 1;    //增加成功
    } else {
        qDebug() << "增加员工信息失败了";
    }
    //1. 新建此员工的打卡记录表格到数据库中，名字：E1_clock_in_out_records
    if (result == 1) {
        QSqlQuery query2(this->employee_info_db);//创建查询对象 迟到早退
        QString prepare_sql = QString("create table if not exists %1_clock_in_out_records "
            "(employee_ID text, name text, clock_in_time text, late_time text, clock_out_time text, early_time text);").arg(ID);//准备SQL语句
        if (!query2.exec(prepare_sql)) {
            qDebug() << "新建员工打卡记录表格失败了";
            result = 0;
        }
        else{
            qDebug() << "新建员工打卡记录表格成功了"<<ID << QString("%1_clock_in_out_records").arg(ID);
        }
        //2. 新建此员工的请假待批准记录表格到数据库中，名字：E1_leave_records_pending
        QSqlQuery query3(this->employee_info_db);//创建查询对象 请假
        QString prepare_sql2 = QString("create table if not exists %1_leave_records_pending (employee_ID text, name text,"
             "leave_type text, leave_date text, leave_time text, cancel_date text, cancel_time text, leave_reason text);")
             .arg(ID);//准备SQL语句
             //3. 新建此员工的请假已批准记录表格到数据库中，名字：E1_leave_records_approved
        QString prepare_sql3 = QString("create table if not exists %1_leave_records_approved (employee_ID text, name text,"
             "leave_type text, leave_date text, leave_time text, cancel_date text, cancel_time text, leave_reason text);")
             .arg(ID);//准备SQL语句
        if (!query2.exec(prepare_sql2) || !query3.exec(prepare_sql3)) {
            qDebug() << "新建员工请假待批准记录表格失败了或新建员工请假已批准记录表格失败了";
            result = 0;
        }
        else{
            qDebug() << "新建员工请假待批准记录表格成功了"<<ID << QString("%1_leave_records_pending").arg(ID);
            qDebug() << "新建员工请假已批准记录表格成功了"<<ID << QString("%1_leave_records_approved").arg(ID);
        }
    }
    return result;
}
//维护打卡时间点表格
void MainWindow::read_clock_in_out_table(){ //读取设置的上班打卡时间点和下班打卡时间点，从配置文件中读取
    QString appDir = QApplication::applicationDirPath();
    QString configPath = appDir + "/clock_in_out_config.ini";
    
    qDebug() << "读取打卡时间配置文件: " << configPath;
    
    // 清空现有数据
    this->clockTimeList.clear();
    
    // 检查文件是否存在
    QFile configFile(configPath);
    if (!configFile.exists()) {
        qDebug() << "工作时间配置文件不存在，使用默认值";
        // 使用默认值
        ClockTime defaultTime;
        defaultTime.clockIn = QTime(9, 0);
        defaultTime.clockOut = QTime(18, 0);
        this->clockTimeList.append(defaultTime);
        return;
    }
    // 读取配置文件
    QSettings settings(configPath, QSettings::IniFormat);
    
    // 读取 ClockInOutTimes 组
    settings.beginGroup("ClockInOutTimes");
    
    // 遍历所有键，找到所有时间配置
    QStringList keys = settings.allKeys();
    QMap<int, QPair<QString, QString>> timeMap;
    
    for (const QString &key : keys) {
        if (key.startsWith("Row")) {//字符串以Row开头
            int row = key.mid(3).split("_").first().toInt();//获取行号
            if (key.endsWith("_ClockIn")) {//字符串以_ClockIn结尾
                // 读取上班打卡时间
                QString clockIn = settings.value(key).toString();
                timeMap[row].first = clockIn;
            } else if (key.endsWith("_ClockOut")) {//字符串以_ClockOut结尾
                // 读取下班打卡时间
                QString clockOut = settings.value(key).toString();
                timeMap[row].second = clockOut;
            }
        }
    }
    
    settings.endGroup();
    
    // 处理读取到的时间
    for (int row = 0; row < timeMap.size(); ++row) {
        if (timeMap.contains(row)) {
            QPair<QString, QString> timePair = timeMap[row];
            QString clockInStr = timePair.first;
            QString clockOutStr = timePair.second;
            
            // 解析时间，支持 HH:mm:ss 格式
            QTime clockIn = QTime::fromString(clockInStr, "HH:mm:ss");
            QTime clockOut = QTime::fromString(clockOutStr, "HH:mm:ss");
            
            // 如果解析失败，尝试 HH:mm 格式
            if (!clockIn.isValid()) {
                clockIn = QTime::fromString(clockInStr, "HH:mm");
            }
            if (!clockOut.isValid()) {
                clockOut = QTime::fromString(clockOutStr, "HH:mm");
            }
            
            if (clockIn.isValid() && clockOut.isValid()) {
                ClockTime time;
                time.clockIn = clockIn;
                time.clockOut = clockOut;
                this->clockTimeList.append(time);
                qDebug() << "读取时间点 " << row << ": " << clockIn.toString() << " - " << clockOut.toString();
            }
        }
    }
    // 如果没有读取到时间点，使用默认值
    if (this->clockTimeList.isEmpty()) {
        qDebug() << "未读取到时间点，使用默认值";
        ClockTime defaultTime;
        defaultTime.clockIn = QTime(9, 0);
        defaultTime.clockOut = QTime(18, 0);
        this->clockTimeList.append(defaultTime);
    }
    
    qDebug() << "最终读取的工作时间点数量: " << this->clockTimeList.size();
}

//接口，记录单个员工的打卡记录
void MainWindow::insert_clock_in_records(int64_t face_id){
    // 通过face_id查询对应的员工姓名和ID
    QString employee_name;
    QString employee_id;
    // 从数据库中查询员工姓名和ID
    QSqlQuery name_ID_query(this->employee_info_db);
    name_ID_query.prepare("SELECT name, ID FROM employee_info WHERE face_id = ?");
    name_ID_query.bindValue(0, QString::number(face_id));
    if (name_ID_query.exec() && name_ID_query.next()) {
        employee_name = name_ID_query.value(0).toString();
        employee_id = name_ID_query.value(1).toString();
        if (employee_id.isEmpty()) {
            qDebug() << "未查询到打卡的员工信息";
            return;
        }
        //设置打卡时间到员工的打卡记录表格
        QString table_name = QString("%1_clock_in_out_records").arg(employee_id);//获取打卡员工的打卡记录表格名称
        QSqlQuery insert_query(this->employee_info_db);//创建查询对象

        QDateTime currentDateTime = this->get_date_time();
        QDateTime clock_in_time = currentDateTime;
        QDateTime clock_out_time = currentDateTime;
        QTime late_time = QTime::fromString("00:00", "HH:mm"); // 默认不迟到（时间）

        if (currentDateTime.time() < this->clockTimeList[0].clockOut) {//1.下班之前打卡
            //避免打卡记录重复，检查是否已存在上班打卡记录 已有上班打卡记录，无法重复插入
            QSqlQuery already_record_query(this->employee_info_db);
            already_record_query.prepare(QString("SELECT * FROM %1 WHERE date(clock_in_time) = date('now')"
                 "AND employee_ID = ?").arg(table_name));
            already_record_query.bindValue(0, employee_id); // 添加员工ID条件
            
            if (already_record_query.exec() && already_record_query.next()) {//2.1如果已存在上班打卡记录，则退出
                qDebug() << "已存在上班打卡记录，无法重复插入";
                return;
            }
            //上班打卡或者吃到打卡
            if(currentDateTime.time() <= this->clockTimeList[0].clockIn){//1.1正常上班
                //1.如果不存在上班打卡记录，则插入上班打卡记录
                insert_query.prepare(QString("INSERT INTO %1 (employee_ID, name, clock_in_time, late_time, clock_out_time, early_time) "
                    "VALUES (?, ?, ?, ?, ?, ?)").arg(table_name));
                insert_query.bindValue(0, employee_id); //插入员工ID
                insert_query.bindValue(1, employee_name); //插入员工姓名
                insert_query.bindValue(2, clock_in_time.toString("yyyy-MM-dd hh:mm:ss")); //插入上班打卡时间
                insert_query.bindValue(3, ""); //插入迟到时间
                insert_query.bindValue(4, ""); //插入下班打卡时间
                insert_query.bindValue(5, ""); //插入早退时间
                if (insert_query.exec()) {
                    qDebug() << "插入上班打卡记录成功";
                } else {
                    qDebug() << "插入上班打卡记录失败: ";
                }
            }else if (currentDateTime.time() > this->clockTimeList[0].clockIn &&
                      currentDateTime.time() < this->clockTimeList[0].clockOut) {//1.2正常上班迟到
                // 计算迟到时间（秒数）
                int total_seconds = this->clockTimeList[0].clockIn.secsTo(currentDateTime.time());
                int hours = total_seconds / 3600;
                int minutes = (total_seconds % 3600) / 60;
                int seconds = total_seconds % 60;
                late_time = QTime(hours, minutes, seconds);
                
                qDebug() << "迟到时间（时间）: " << late_time.toString();
                insert_query.prepare(QString("INSERT INTO %1 (employee_ID, name, clock_in_time, late_time,"
                    "clock_out_time, early_time) VALUES (?, ?, ?, ?, ?, ?)").arg(table_name));
                insert_query.bindValue(0, employee_id); //插入员工ID
                insert_query.bindValue(1, employee_name); //插入员工姓名
                insert_query.bindValue(2, clock_in_time.toString("yyyy-MM-dd hh:mm:ss")); //插入上班打卡时间
                insert_query.bindValue(3, late_time.toString("HH:mm:ss")); //插入迟到时间（时间）
                insert_query.bindValue(4, ""); //插入下班打卡时间
                insert_query.bindValue(5, ""); //插入早退时间
                if (insert_query.exec()) {
                    qDebug() << "增加迟到时间成功";
                } else {
                    qDebug() << "增加迟到时间失败: " << late_time.toString();
                }
            }
        }else if (currentDateTime.time() >= this->clockTimeList[0].clockOut) {//3.正常下班打卡
            //检查是否上班打卡
            QSqlQuery clock_in_record_query(this->employee_info_db);
            clock_in_record_query.prepare(QString("SELECT * FROM %1 WHERE date(clock_in_time) "
                " = date(?) AND employee_ID = ? ").arg(table_name));
            clock_in_record_query.bindValue(0, currentDateTime.date().toString("yyyy-MM-dd"));
            clock_in_record_query.bindValue(1, employee_id); // 添加员工ID条件
            if (clock_in_record_query.exec() && !clock_in_record_query.next()) {//2.1如果已存在上班打卡记录，则退出
                qDebug() << "不存在上班打卡记录，下班打卡失败";
                return;
            }
            clock_out_time = currentDateTime; //更新下班打卡时间
            insert_query.prepare(QString("UPDATE %1 SET clock_out_time = ? WHERE employee_ID = ?").arg(table_name));
            insert_query.bindValue(0, clock_out_time.toString("yyyy-MM-dd hh:mm:ss")); //更新下班打卡时间
            insert_query.bindValue(1, employee_id); //根据表格中员工ID查询已打卡记录并更新下班打卡时间
            if (insert_query.exec()) {
                qDebug() << "更新下班打卡时间成功";
            } else {
                qDebug() << "更新下班打卡时间失败: ";
            }
        }
    }
}
//接口，将员工请假单存入数据库中,存入暂未批准的请假记录表格中，待批准
//employee_ID text, name text,"
//"leave_type text, leave_date text, leave_time text, cancel_date text, cancel_time text, leave_reason text
//flage: pending-待批准，approved-已批准
void MainWindow::insert_leave_records(QString logined_ID, QJsonObject leave_record, QString flage){
    QString employee_ID = logined_ID;//获取员工ID
    QString table_name = QString("%1_leave_records_%2").arg(employee_ID, flage);//获取打卡员工的请假记录表格名称
    
    // 从JSON对象中获取请假记录数组
    QJsonArray records_array = leave_record["records"].toArray();
    
    // 遍历每一条请假记录
    for (int i = 0; i < records_array.size(); ++i) {
        QJsonObject record = records_array[i].toObject();
        
        QString leave_type = record["leave_type"].toString();//获取请假类型
        QString start_date = record["start_date"].toString();//获取开始日期
        QString start_time = record["start_time"].toString();//获取开始时间
        QString end_date = record["end_date"].toString();//获取结束日期
        QString end_time = record["end_time"].toString();//获取结束时间
        QString leave_reason = record["reason"].toString();//获取请假原因
    
        QSqlQuery insert_query(this->employee_info_db);//创建查询对象
        insert_query.prepare(QString("INSERT INTO %1 (employee_ID, name, leave_type, leave_date, leave_time, "
            "cancel_date, cancel_time, leave_reason) VALUES (?, ?, ?, ?, ?, ?, ?, ?)").arg(table_name));
        insert_query.bindValue(0, employee_ID); //插入员工ID
        insert_query.bindValue(1, ""); //插入员工姓名
        insert_query.bindValue(2, leave_type); //插入请假类型
        insert_query.bindValue(3, start_date); //插入请假开始日期
        insert_query.bindValue(4, start_time); //插入请假开始时间
        insert_query.bindValue(5, end_date); //插入请假结束日期
        insert_query.bindValue(6, end_time); //插入请假结束时间
        insert_query.bindValue(7, leave_reason); //插入请假原因
        
        if (insert_query.exec()) {
            qDebug() << "插入请假待批准记录成功:" << start_date<< start_time << "-" << end_date << end_time;
        } else {
            qDebug() << "插入请假待批准记录失败: "<< insert_query.lastError().text();
            // 输出JSON对象用于调试
            QJsonDocument doc(leave_record);
            qDebug() << "请假申请JSON:" << doc.toJson(QJsonDocument::Compact);
        }
    }
    //将申请发送到服务器
    // 先根据logined_ID查询员工的名字
    QString employee_name;
    QSqlQuery name_query(this->employee_info_db);
    name_query.prepare("SELECT name FROM employee_info WHERE ID = ?");
    name_query.bindValue(0, logined_ID);
    if (name_query.exec() && name_query.next()) {
        employee_name = name_query.value(0).toString();
    } else {
        qDebug() << "查询员工姓名失败";
        QMessageBox::warning(this, "警告", "查询员工姓名失败");
        employee_name = "";
        return;
    }
    //组合请假申请JSON对象
    QJsonObject leave_application;//请假申请JSON对象
    leave_application["ID"] = logined_ID;//获取员工ID
    leave_application["name"] = employee_name;//获取员工姓名
    leave_application["records"] = records_array;//增加请假记录数组对象
    this->tcp_server->employee_leave_application(leave_application);
}

//接口，查询当前登录员工的请假已批准记录
QJsonObject MainWindow::query_leave_records(QString logined_ID){
    QString employee_ID = logined_ID;//获取员工ID
    QString table_name = QString("%1_leave_records_approved").arg(employee_ID);//获取打卡员工的请假已批准记录表格名称
    QSqlQuery query(this->employee_info_db);//创建查询对象
    query.prepare(QString("SELECT * FROM %1 WHERE employee_ID = ? AND strftime('%Y', leave_date) = strftime('%Y', 'now')").arg(table_name));
    query.bindValue(0, employee_ID); // 添加员工ID条件
    if (query.exec()) {//执行SQL语句
        QJsonArray leave_record_array;
        while (query.next()) {//如果有记录
            QJsonObject record;
            record["leave_type"] = query.value(2).toString();//获取请假类型
            record["start_date"] = query.value(3).toString();//获取开始日期
            record["start_time"] = query.value(4).toString();//获取开始时间
            record["end_date"] = query.value(5).toString();//获取结束日期
            record["end_time"] = query.value(6).toString();//获取结束时间
            record["reason"] = query.value(7).toString();//获取请假原因
            leave_record_array.append(record);
        }
        QJsonObject leave_record;
        leave_record["ID"] = employee_ID;//获取员工ID
        leave_record["records"] = leave_record_array;
        return leave_record;
    }
    else{
        qDebug() << "查询请假记录失败了"<< query.lastError().text();
        return QJsonObject();
    }
}

//接口，获取员工信息在数据库中的人数
int MainWindow::get_employee_count(){
    int count = 0;
    QSqlQuery query(this->employee_info_db);//创建查询对象
    query.prepare("SELECT COUNT(*) FROM employee_info");//准备SQL语句
    if (query.exec()) {//执行SQL语句
        if (query.next()) {//如果有记录
            count = query.value(0).toInt();//获取记录数
        }
    }
    else{
        qDebug() << "获取员工人数失败了";
    }
    return count;
}
//接口，获取当前登录员工的入职时间
QDateTime MainWindow::get_hire_time(QString logined_ID){
    QDateTime hire_time = QDateTime();
    QSqlQuery query(this->employee_info_db);//创建查询对象
    query.prepare("SELECT hire_time FROM employee_info WHERE ID = ?");//根据员工ID查询入职时间
    query.bindValue(0, logined_ID);//添加员工ID条件
    if (query.exec()) {//执行SQL语句
        if (query.next()) {//如果有记录
            hire_time = query.value(0).toDateTime();//获取入职时间
        }
    }
    else{
        qDebug() << "获取入职时间失败了";
    }
    return hire_time;
}

//接口，将注册的员工照片增加到opencv人脸引擎中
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
//接口，验证员工人脸
std::tuple<float, int64_t> MainWindow::verify_employee_face(cv::Mat face_mat){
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

void MainWindow::on_pushButton_login_clicked() // 跳转到主界面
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
    QSqlQuery query(this->employee_info_db);//创建查询对象
    query.prepare("SELECT * FROM employee_info WHERE phone_number = ?");//准备SQL语句
    //查询结果包含 姓名、密码、手机号、ID、入职时间、人脸照片的字节数组
    query.bindValue(0, phone_number);//绑定员工手机号参数
    if (query.exec()) {//执行SQL语句
        if (query.next()) {//如果根据手机号查询到记录
            if (query.value(1).toString() == password && !query.value(3).toString().isEmpty()) {//如果密码正确
                EmployeeInfoManager * employee_info_manager = new EmployeeInfoManager(this, query.value(3).toString());//继承背景并传递员工ID
                employee_info_manager->show();//显示员工信息管理窗口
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
void MainWindow::timer1_timeout() {
  // 在定时器超时时执行的代码
  // 切换主界面的背景颜色
  QColor randomColor = QColor::fromRgb(qrand() % 256, qrand() % 256,
                                       qrand() % 256); // 生成一个随机颜色
  this->setStyleSheet(QString("background-color: " + randomColor.name()));
}

void MainWindow::on_pbt_open_tcp_cw_clicked() { // 打开tcp通信窗口
//   tcp_communication_window *tcp_cw1 = new tcp_communication_window(this);
//   tcp_cw1->show();
//   this->hide();
}
// 打开相机窗口
void MainWindow::on_pushButton_open_camera_clicked() {

}
// 图书管理
void MainWindow::on_pushButton_open_book_manager_clicked() {
//  DataBaseDemo *db_demo1 = new DataBaseDemo(this);
//  db_demo1->show();
//  this->hide();
}
    //打开考勤界面
void MainWindow::on_pushButton_open_attendance_clicked()
{
    AttendanceTerminal *attendance_terminal1 = new AttendanceTerminal(this);
    attendance_terminal1->show();
    this->hide();
}

