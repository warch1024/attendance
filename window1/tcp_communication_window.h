#ifndef TCP_COMMUNICATION_WINDOW_H
#define TCP_COMMUNICATION_WINDOW_H

#include <QMainWindow>
#include <QTcpServer>

namespace Ui {
class tcp_communication_window;
}

class tcp_communication_window : public QMainWindow
{
    Q_OBJECT

public:
    explicit tcp_communication_window(QWidget *parent = nullptr);
    ~tcp_communication_window();
    //接口，将请假申请发送到服务器
    void employee_leave_application( const QJsonObject& leave_application);
    private slots:
    void on_tcp_cw_back_bt_clicked();
    void handle_server_data(); // 处理服务器发送数据事件

    void on_pushButton_tcp_cw_send_clicked();

private:
    Ui::tcp_communication_window *ui;
    QTcpSocket *server_socket; //本机的tcp客户端socket
    QString server_ip;  // 服务器ip地址
    quint16 server_port;     // 服务器端口号
    void tcp_client_start(QString server_ip, int server_port);    //启动tcp客户端
    bool send_json_data( const QJsonObject& json_data, QTcpSocket *server_socket);    //发送json数据给服务器
    void approval_leave_application( const QJsonObject& approval_leave_application);//将批准的请假申请写入数据库的批准假期申请表格
};

#endif // TCP_COMMUNICATION_WINDOW_H
