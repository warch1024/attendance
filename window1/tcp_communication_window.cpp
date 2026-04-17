#include "tcp_communication_window.h"
#include "qtcpsocket.h"
#include "ui_tcp_communication_window.h"
#include <QTcpServer>
#include <QTcpSocket>
#include <QMessageBox>
#include <QVector>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <cstdint>
#include "login_window.h"

tcp_communication_window::tcp_communication_window(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::tcp_communication_window) {
    ui->setupUi(this);
    this->setAttribute(Qt::WA_DeleteOnClose, true); // 窗口关闭时自动销毁
    this->server_ip = "192.168.11.87"; // 要连接的服务器ip为192.168.11.87
    this->server_port = 40000; // 要连接的服务器端口号为40000
    // 默认禁用发送消息按钮
    ui->pushButton_tcp_cw_send->setEnabled(false);
    this->tcp_client_start(this->server_ip, this->server_port);//启动tcp客户端
}

tcp_communication_window::~tcp_communication_window() {
  delete ui;
  this->server_socket->close(); // 关闭tcp客户端
}
// 启动tcp客户端
void tcp_communication_window::tcp_client_start(QString server_ip, int server_port) {
    // 启动tcp客户端
    this->server_socket = new QTcpSocket(this);
    // 设置客户端的ip和端口号
    // this->client_socket->bind(QHostAddress::Any); // 绑定随机端口号
    this->server_socket->connectToHost(server_ip, server_port); // 连接服务器
    // 连接成功
    if (this->server_socket->waitForConnected(3000)) { // 等待连接服务器
            qDebug() << "成功连接服务器";
            ui->pushButton_tcp_cw_send->setEnabled(true); // 启用发送消息按钮
            // 连接成功后，连接服务器发送数据信号到槽函数
            connect(this->server_socket, &QTcpSocket::readyRead, this,
                    &tcp_communication_window::handle_server_data);
            // 将连接到的服务器ip和端口号显示在标签上
            QString peerAddress = this->server_socket->peerAddress().toString(); // 获取服务器地址
            QString ipv4 = peerAddress.mid(peerAddress.lastIndexOf(":") + 1); // 提取ipv4地址
            ui->tcp_cw_server_info_lb->setText("已连接服务器:" + ipv4 + ":" + QString::number(this->server_socket->peerPort())); // 显示连接到的服务器ip和端口号
    } else {
        qDebug() << "连接服务器失败"<<this->server_socket->errorString();
    }
}
// 统一处理服务器发送过来的数据
void tcp_communication_window::handle_server_data() {
  QTcpSocket *server_socket = (QTcpSocket *)sender(); // 获取发送信号的服务器socket
  if (server_socket) {
    // 读取服务器发送的数据
        QByteArray server_data = server_socket->readAll();
        // 将数据解析为JSON对象
        QJsonDocument server_jsonDoc = QJsonDocument::fromJson(server_data);
        QJsonObject server_jsonObj = server_jsonDoc.object();
        // 提取请求类型、员工ID、员工姓名、请假记录数组
        QString communication_type = server_jsonObj.value("communication_type").toString();
        if(communication_type == "approval_leave_application"){
            // 处理请假申请请求
            server_jsonObj.remove("communication_type");// 移除指令类型字段
            this->approval_leave_application(server_jsonObj);//将此条申请写入数据库的批准假期申请表格
        }

        // 提取ipv4地址和端口号
        QString peerAddress = server_socket->peerAddress().toString(); // 获取发信的服务器地址
        QString ipv4 = peerAddress.mid(peerAddress.lastIndexOf(":") + 1) + ":" + QString::number(server_socket->peerPort()) + ": ";
        // 转换为字符串用于显示
        QString server_msg = QString::fromUtf8(server_jsonDoc.toJson(QJsonDocument::Compact));
        // 打印服务器发送的数据
        qDebug() << "服务器" << ipv4<< ":" << peerAddress << "发送数据:" << server_msg;
  }
}
//将批准的请假申请写入数据库的批准假期申请表格
void tcp_communication_window::approval_leave_application( const QJsonObject& approval_leave_application){
    // 提取员工ID、员工姓名、请假记录数组
    QString ID = approval_leave_application.value("ID").toString();
    // 调用数据库函数插入请假记录
    // 调用父窗口的函数
    QWidget *parentWidget = this->parentWidget();
    if (parentWidget) {
        // 尝试转换为login_window类型以调用其方法
        MainWindow *loginWin = qobject_cast<MainWindow*>(parentWidget);
        if (loginWin) {
            loginWin->insert_leave_records(ID, approval_leave_application, "approved");
        } else {
            qDebug() << "父窗口类型不匹配，无法调用insert_leave_records";
        }
    }
}
// tcp通信界面客户端的点击发送按钮
void tcp_communication_window::on_pushButton_tcp_cw_send_clicked() {
  // 发送数据给服务器
  if (this->server_socket) {
    QByteArray data = ui->textEdit_tcp_cw_send_to_server->toPlainText().toUtf8();
    this->server_socket->write(data); // 发送数据给服务器
  }
}

//接口，将请假申请发送到服务器
void tcp_communication_window::employee_leave_application( const QJsonObject& leave_application){
    QJsonObject json_data = leave_application;// 请假申请JSON对象
    json_data["communication_type"] = "leave_application";// 增加通信类型字段
    // 发送数据给服务器
    if(this->send_json_data(json_data, this->server_socket)){
        qDebug() << "成功发送请假申请";
    }
    else{
        qDebug() << "发送请假申请失败";
    }
}
//接口，发送json数据给服务器
bool tcp_communication_window::send_json_data( const QJsonObject& json_data, QTcpSocket *server_socket){
    QJsonDocument doc(json_data);
    QByteArray data = doc.toJson(QJsonDocument::Compact);
    // 发送数据给服务器
    if (server_socket) {
        qint64 bytes_written = server_socket->write(data); // 发送数据给服务器
        if (bytes_written == -1 || bytes_written != data.size()) {
            qDebug() << "发送数据给服务器失败";
            return false;
        }
        else {
            qDebug() << "成功发送数据给服务器";
            return true;
        }
    }
    return false;
}
//返回主窗口
void tcp_communication_window::on_tcp_cw_back_bt_clicked() // 点击返回按钮
{
  // 先关闭窗口并显示父窗口（在删除任何对象之前）
  if (QWidget *parent = QWidget::parentWidget()) {
    parent->show(); // 再显示父窗口
    this->close();  // 先关闭当前窗口
  }
}