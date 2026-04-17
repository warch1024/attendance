#include "tcp_communication_window.h"
#include "qjsondocument.h"
#include "qjsonobject.h"
#include "ui_tcp_communication_window.h"
#include <QTcpServer>
#include <QTcpSocket>
#include <QMessageBox>
#include <QVector>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include<QStandardItemModel>

tcp_communication_window::tcp_communication_window(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::tcp_communication_window) {
    ui->setupUi(this);
    this->setAttribute(Qt::WA_DeleteOnClose, true); // 窗口关闭时自动销毁
    this->tcp_server.setParent(this); // 设置tcp服务器对象的父对象为当前窗口，确保在窗口关闭时自动销毁
    this->init_mutex_button(); // 初始化互斥按钮组事件

    this->server_ip = "192.168.11.87"; // 设置默认服务器ip为192.168.11.87
    this->server_port = 40000; // 设置默认服务器端口号为40000
    this->tcp_server_start(this->server_ip, this->server_port); // 启动tcp服务器
    this->client_sockets = new QVector<QTcpSocket *>(); // 创建客户端套接字指针向量
}

tcp_communication_window::~tcp_communication_window() {
  delete ui;
  this->tcp_server.close();     // 关闭tcp服务器
  // 关闭所有客户端套接字
  for (auto socket : *this->client_sockets) {
    socket->close();
  }
  // 清空客户端套接字指针向量
  this->client_sockets->clear();
  // 释放内存
  delete this->client_sockets; // 释放客户端套接字指针向量
}
// 启动tcp服务器
void tcp_communication_window::tcp_server_start(QString server_ip, int server_port) {
    // 设置最大挂起连接数
    this->tcp_server.setMaxPendingConnections(300); // 设置最大挂起连接数
    // 连接新连接信号到槽函数
    connect(&this->tcp_server, &QTcpServer::newConnection, this,
         &tcp_communication_window::handle_new_connection);
    //监听指定ip和端口号
    bool is_listening = this->tcp_server.listen(QHostAddress(server_ip), server_port);    
    // 检查是否成功成功
    if (is_listening) {
        qDebug() << "服务器监听成功";
    } else {
        qDebug() << "服务器监听失败";
    }

}
// 处理服务器的新连接事件
void tcp_communication_window::handle_new_connection() { // 新连接客户端
    qDebug() << "有新连接客户端";
  QTcpSocket *new_socket = this->tcp_server.nextPendingConnection(); // 获取新连接的客户端套接字
  if (new_socket) {
        // 连接成功
        this->client_sockets->push_back(new_socket); //添加新连接的客户端套接字指针到向量
        // 打印客户端地址和端口号
        qDebug() << "新连接成功" << new_socket->peerAddress().toString()<< new_socket->peerPort(); // 打印客户端地址和端口号
        // 将客户端地址和端口号添加到列表框中
        QString peerAddress = new_socket->peerAddress().toString(); // 获取客户端地址
        // 提取ipv4地址和端口号
        QString ipv4 = peerAddress.mid(peerAddress.lastIndexOf(":") + 1);
        // 处理客户端发来的信息
        connect(new_socket, &QTcpSocket::readyRead, this,   // 连接客户端socket的readyRead信号到槽函数handle_client_data
                &tcp_communication_window::handle_client_data);
        connect(new_socket, &QTcpSocket::disconnected, this,     // 连接客户端socket的disconnected信号到槽函数handle_client_disconnected
                &tcp_communication_window::handle_client_disconnected);
  } else {
    // 连接失败
    qDebug() << "新连接失败";
  }
}
//主页的互斥按钮组初始化
void tcp_communication_window::init_mutex_button() {
    // 1. 创建按钮组
    this->switch_page_btnGroup = new QButtonGroup(this);
    // 2. 设置互斥（必须！只能选一个）
    this->switch_page_btnGroup->setExclusive(true);

    // 3. 把你界面上的按钮全部加进去
    this->switch_page_btnGroup->addButton(ui->pushButton_leave_management, 0);  // 按钮1，ID=0,请假管理按钮
    this->switch_page_btnGroup->addButton(ui->pushButton_employee_management, 1);  // 按钮2，ID=1,员工管理按钮
    ui->pushButton_leave_management->setCheckable(true);
    ui->pushButton_employee_management->setCheckable(true);
    // 点击切换页面
    connect(ui->pushButton_leave_management, &QPushButton::clicked, this, [=](int id) {
        ui->stackedWidget->setCurrentIndex(0);//请假管理页
    });
    connect(ui->pushButton_employee_management, &QPushButton::clicked, this, [=](int id) {
        ui->stackedWidget->setCurrentIndex(1);//员工管理页
    });
}

// 处理客户端断开连接事件
void tcp_communication_window::handle_client_disconnected() { // 处理客户端断开连接事件
  // 处理客户端断开连接事件
  QTcpSocket *client_socket = (QTcpSocket *)sender(); // 获取发送信号的客户端socket
  if (client_socket) {
    //1从列表框删除QListWidgetItem项
    //2不用 释放QListWidgetItem的data存储的QTcpSocket对象指针
    //3从vector移除客户端QTcpSocket指针的成员变量
    //5释放客户端QTcpSocket对象的内存空间
    // 从列表框中移除客户端socket项
    QString peerAddress = client_socket->peerAddress().toString(); // 获取已断开客户端的ip
    // 提取ipv4地址和端口号
    QString ipv4 = peerAddress.mid(peerAddress.lastIndexOf(":") + 1);
    ipv4 += ("@" + QString::number(client_socket->peerPort()));//获取已断开的客户端的ip和端口号
    qDebug() << "已断开客户端:" << ipv4;
    // 从vector移除客户端QTcpSocket指针的成员变量
    this->client_sockets->removeOne(client_socket);
    // 最后关闭连接到此服务器的客户端socket
    client_socket->close();
    // 无需释放客户端QTcpSocket对象的内存空间，由tcp_server对象管理
  }
}
//接口，发送json数据给指定客户端
bool tcp_communication_window::send_json_data( const QJsonObject& json_data, QTcpSocket *client_socket){
    QJsonDocument doc(json_data);
    QByteArray data = doc.toJson(QJsonDocument::Compact);
    // 发送数据给客户端
    if (client_socket) {
        qint64 bytes_written = client_socket->write(data); // 发送数据给客户端
        if (bytes_written == -1 || bytes_written != data.size()) {
            qDebug() << "发送数据给客户端失败";
            return false;
        }
        else {
            qDebug() << "成功发送数据给客户端";
            return true;
        }
    }
    return false;
}
// 处理服务器接收客户端发送过来的数据
/*
统一通信协议：全部包装成json对象
第一个字段为指令类型，第二个字段为指令参数
*/
void tcp_communication_window::handle_client_data() {
    // 处理客户端发送数据事件
    QTcpSocket *client_socket = (QTcpSocket *)sender(); // 获取发送信号的客户端socket
    if (client_socket) {
        // 读取客户端发送的数据
        QByteArray client_data = client_socket->readAll();
        // 将数据解析为JSON对象
        QJsonDocument client_jsonDoc = QJsonDocument::fromJson(client_data);
        QJsonObject client_jsonObj = client_jsonDoc.object();
        // 提取请求类型、员工ID、员工姓名、请假记录数组
        QString communication_type = client_jsonObj.value("communication_type").toString();
        if(communication_type == "leave_application"){
            // 处理请假申请请求
            client_jsonObj.remove("communication_type");// 移除指令类型字段
            this->approval_leave_application(client_jsonObj, client_socket);
        }

        // 提取ipv4地址和端口号
        QString peerAddress = client_socket->peerAddress().toString(); // 获取客户端地址
        QString ipv4 = peerAddress.mid(peerAddress.lastIndexOf(":") + 1) + ":" + QString::number(client_socket->peerPort()) + ": ";
        // 转换为字符串用于显示
        QString client_msg = QString::fromUtf8(client_jsonDoc.toJson(QJsonDocument::Compact));
        // 打印客户端发送的数据
        qDebug() << "客户端" << ipv4<< ":" << peerAddress << "发送数据:" << client_msg;
    }
}

//请假申请处理审批
void tcp_communication_window::approval_leave_application(const QJsonObject& application_jsonObj, QTcpSocket *client_socket) {
    // 解析请假申请JSON数据
    QString employee_ID = application_jsonObj["ID"].toString();
    QString employee_name = application_jsonObj["name"].toString();
    QJsonArray records_array = application_jsonObj["records"].toArray();

    // 存储完整申请数据, VECTOR和列表项索引对应
    QJsonObject full_application = application_jsonObj;
    this->leave_applications.append(QPair<QTcpSocket*, QJsonObject>(client_socket, full_application));

    // 在列表中显示员工姓名和ID
    QString displayText = "申请人：" + employee_name + " (" + "员工ID：" + employee_ID + ")";
    QListWidgetItem *item = new QListWidgetItem(displayText);
    item->setData(Qt::UserRole, QVariant::fromValue(this->leave_applications.size() - 1));
    ui->listWidget_leave_application->addItem(item);
}

// 点击请假申请列表项
void tcp_communication_window::on_listWidget_leave_application_itemClicked(QListWidgetItem *item) {
    // 获取存储的索引
    int index = item->data(Qt::UserRole).toInt();// 获取请假申请在leave量中的索引
    if (index < 0 || index >= this->leave_applications.size()) {
        return;
    }

    QJsonObject application = this->leave_applications.at(index).second;
    QJsonArray records = application["records"].toArray();

    // 删除旧模型
    QAbstractItemModel *oldModel = ui->tableView_application_detail->model();
    if (oldModel) {
        delete oldModel;
    }
    // 创建表格模型
    QStandardItemModel *model = new QStandardItemModel();
    model->setHorizontalHeaderLabels(QStringList() << "类型" << "开始日期" << "开始时间" << "结束日期" << "结束时间" << "原因");

    // 填充数据
    for (int i = 0; i < records.size(); ++i) {
        QJsonObject record = records.at(i).toObject();
        model->appendRow(QList<QStandardItem *>()
            << new QStandardItem(record["leave_type"].toString())
            << new QStandardItem(record["start_date"].toString())
            << new QStandardItem(record["start_time"].toString())
            << new QStandardItem(record["end_date"].toString())
            << new QStandardItem(record["end_time"].toString())
            << new QStandardItem(record["reason"].toString())
        );
    }

    // 设置到tableView
    ui->tableView_application_detail->setModel(model);
    ui->tableView_application_detail->resizeColumnsToContents();
}
void tcp_communication_window::on_tcp_cw_back_bt_clicked() // 点击返回按钮
{
  // 先关闭窗口并显示父窗口（在删除任何对象之前）
  if (QWidget *parent = QWidget::parentWidget()) {
    parent->show(); // 再显示父窗口
    this->close();  // 先关闭当前窗口
  }
}
//批准此条请假申请
void tcp_communication_window::on_pushButton_approval_clicked()
{
    // 获取选中的请假申请项
    QListWidgetItem *selectedItem = ui->listWidget_leave_application->currentItem();
    if (!selectedItem) {
        return;
    }
    // 获取请假申请在leave_applications中的索引
    int index = selectedItem->data(Qt::UserRole).toInt();
    if (index < 0 || index >= this->leave_applications.size()) {
        return;
    }
    // 发送批准指令给客户端
    QJsonObject approval_jsonObj = this->leave_applications.at(index).second;
    approval_jsonObj["communication_type"] = "approval_leave_application";
    this->send_json_data(approval_jsonObj, this->leave_applications.at(index).first);
}
//驳回此条请假申请
void tcp_communication_window::on_pushButton_rejected_clicked()
{
    // 获取选中的请假申请项
    QListWidgetItem *selectedItem = ui->listWidget_leave_application->currentItem();
    if (!selectedItem) {
        return;
    }
    // 获取请假申请在leave_applications中的索引
    int index = selectedItem->data(Qt::UserRole).toInt();
    if (index < 0 || index >= this->leave_applications.size()) {
        return;
    }
    // 发送驳回指令给客户端
    QJsonObject reject_jsonObj = this->leave_applications.at(index).second;
    reject_jsonObj["communication_type"] = "reject_leave_application";
    this->send_json_data(reject_jsonObj, this->leave_applications.at(index).first);
    // 从列表中删除选中的项
    delete ui->listWidget_leave_application->takeItem(ui->listWidget_leave_application->row(selectedItem));
    // 从vector中删除此条请假申请, 并更新索引
    this->leave_applications.removeAt(index);
}

