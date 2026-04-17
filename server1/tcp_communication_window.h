#ifndef TCP_COMMUNICATION_WINDOW_H
#define TCP_COMMUNICATION_WINDOW_H

#include "qpair.h"
#include <QMainWindow>
#include <QTcpServer>
#include <QButtonGroup>
#include <QVector>
#include<QListWidgetItem>


namespace Ui {
class tcp_communication_window;
}

class tcp_communication_window : public QMainWindow
{
    Q_OBJECT

public:
    explicit tcp_communication_window(QWidget *parent = nullptr);
    ~tcp_communication_window();
    
    private slots:
    void handle_new_connection();
    void on_tcp_cw_back_bt_clicked();
    void handle_client_data(); // 处理客户端发送数据事件
    void on_listWidget_leave_application_itemClicked(QListWidgetItem *item);

    void on_pushButton_approval_clicked();

    void on_pushButton_rejected_clicked();

private:
    Ui::tcp_communication_window *ui;
    QTcpServer tcp_server;
    QString server_ip;  // 本机服务器ip地址
    quint16 server_port;     // 本机服务器端口号
    QVector<QTcpSocket *> *client_sockets; // 客户端套接字指针向量
    QVector<QPair<QTcpSocket*, QJsonObject>> leave_applications; // 请假申请数据存储
    void handle_client_disconnected(); // 处理客户端断开连接事件
    void init_mutex_button(); // 初始化互斥按钮组事件
    QButtonGroup *switch_page_btnGroup; // 切换页面按钮组
    void tcp_server_start(QString server_ip, int server_port);    //启动tcp服务器
    void approval_leave_application(const QJsonObject& application_jsonObj, QTcpSocket *client_socket); // 处理请假申请请求类型
    bool send_json_data( const QJsonObject& json_data, QTcpSocket *client_socket); // 发送json数据给指定客户端
};

#endif // TCP_COMMUNICATION_WINDOW_H
