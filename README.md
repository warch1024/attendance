# Attendance 人脸识别考勤系统 (Client端)

基于Qt5和SeetaFace的人脸识别考勤管理系统客户端，支持员工登录、人脸考勤打卡、请假申请和TCP网络通信等功能。与服务端配合使用，构成完整的考勤管理系统。

## 项目结构

```
attendance/
├── window1/                          # 主项目目录
│   ├── main.cpp                     # 程序入口
│   ├── window1.pro                  # Qt项目配置文件
│   ├── login_window.*               # 员工登录窗口
│   ├── logup_dialog.*               # 员工注册对话框（新员工注册+人脸录入）
│   ├── attendance_terminal.*        # 考勤终端（人脸识别打卡）
│   ├── employee_info_manager.*      # 员工信息管理（信息管理、请假申请、打卡配置）
│   ├── tcp_communication_window.*   # TCP客户端通信窗口（连接服务器）
│   ├── resources/                   # 资源文件目录
│   │   ├── face/                   # 人脸照片目录
│   │   └── *.png/jpg               # 背景图、图标等资源
│   └── background.qrc              # Qt资源编译文件
├── build-window1-Desktop_Qt_5_14_2_MinGW_64_bit-Debug/  # 构建目录
└── .vscode/                        # VSCode配置目录
```

## 功能模块

### 1. 登录窗口 (Login Window)
- 员工账号密码登录
- 密码显示/隐藏切换（眼睛图标）
- 登录验证成功后跳转主界面
- 调用SeetaFace人脸识别引擎进行身份验证

### 2. 注册窗口 (Signup Dialog)
- 新员工注册功能
- 摄像头实时预览
- 拍照采集人脸照片
- 将人脸照片存入数据库并注册到人脸识别引擎
- 获取网络时间作为入职时间

### 3. 考勤终端 (Attendance Terminal)
- 调用本地摄像头进行实时预览
- 定时捕获视频帧进行人脸检测
- 使用SeetaFace人脸识别验证员工身份
- 验证成功后自动记录打卡时间
- 支持上班打卡和下班打卡
- 获取网络时间确保打卡时间准确

### 4. 员工信息管理 (Employee Info Manager)
- **打卡时间配置**：配置上班打卡时间和下班打卡时间
- **请假申请**：提交请假申请（请假类型、开始时间、结束时间、原因）
- **请假历史查询**：查看历史请假记录
- **年假余额查询**：查看年假剩余天数
- **假期规则配置**：配置年假规则
- **个人信息修改**：修改个人信息和密码

### 5. TCP客户端模块 (TCP Client)
- 作为TCP客户端连接服务端
- 将请假申请发送到服务器审批
- 接收服务器返回的审批结果
- 使用JSON格式进行数据通信

## 技术栈

| 类别 | 技术 |
|------|------|
| GUI框架 | Qt5 (Qt Widgets) |
| 人脸识别 | SeetaFace 2.0 |
| 图像处理 | OpenCV 4.5.2 |
| 数据库 | SQLite |
| 通信协议 | TCP/IP |
| 数据格式 | JSON |
| 时间同步 | HTTP网络时间协议 |

## 依赖环境

### 编译环境
- Qt 5.14.2 或更高版本
- MinGW 64-bit 编译器

### 第三方库
- **SeetaFace**: 中科院人脸识别引擎
  - 人脸检测 (Face Detection): `fd_2_00.dat`
  - 人脸识别 (Face Recognition): `fr_2_10.dat`
  - 人脸关键点 (Point Detection): `pd_2_00_pts5.dat`
- **OpenCV 4.5.2**: 图像处理库

### 外部依赖路径（需在pro文件中配置）
```
INCLUDEPATH += your_path/SeetaFace/include
INCLUDEPATH += your_path/opencv452/include
LIBS += your_path/SeetaFace/lib/libSeeta*.a
LIBS += your_path/opencv452/x64/mingw/lib/libopencv*.a
```

## 构建方法

### 1. 环境准备

```bash
# 安装Qt 5.14.2或更高版本
# 安装MinGW 64-bit编译器
# 克隆SeetaFace源码并编译
git clone https://github.com/seetaface/SeetaFace.git
```

### 2. 配置第三方库路径

修改 `window1/window1.pro` 中的INCLUDEPATH和LIBS路径，指向本地SeetaFace和OpenCV的安装位置：

```
INCLUDEPATH += your_path/SeetaFace/include
INCLUDEPATH += your_path/opencv452/include
LIBS += your_path/SeetaFace/lib/libSeeta*.a
LIBS += your_path/opencv452/x64/mingw/lib/libopencv*.a
```

### 3. 编译项目

```bash
cd window1
qmake window1.pro
mingw32-make
```

或在Qt Creator中直接打开 `window1.pro` 并运行。

### 4. 运行程序

编译成功后，可执行文件位于构建目录的debug或release文件夹中：

```bash
./build-window1-Desktop_Qt_5_14_2_MinGW_64_bit-Debug/debug/window1.exe
```

运行前请确保：
- 数据库文件 `employee_info.db` 位于程序同目录
- SeetaFace模型文件位于指定路径
- 服务端已启动并运行

## 数据库结构

### 员工信息表 (employee_info)
| 字段 | 类型 | 说明 |
|------|------|------|
| name | TEXT | 员工姓名 |
| password | TEXT | 登录密码 |
| phone_number | TEXT | 手机号 |
| ID | TEXT | 员工编号（唯一） |
| face_id | TEXT | 人脸识别ID |
| hire_time | TEXT | 入职时间 |
| face_photo | BLOB | 人脸照片二进制数据 |

### 考勤记录表 (attendance_records_*)
自动为每个员工创建打卡记录表格

### 请假记录表 (leave_records_*)
自动为每个员工创建请假记录表格

## 通信协议

### 请假申请格式
```json
{
    "communication_type": "leave_application",
    "ID": "E1",
    "name": "张三",
    "records": [
        {
            "leave_type": "事假",
            "start_date": "2024-01-15",
            "start_time": "09:00",
            "end_date": "2024-01-15",
            "end_time": "18:00",
            "reason": "个人事务"
        }
    ]
}
```

### 审批回复格式
```json
{
    "communication_type": "approval_leave_application",
    "ID": "E1",
    "name": "张三",
    "records": [...]
}
```

## 项目特性

- **人脸识别考勤**: 采用中科院SeetaFace引擎，支持高精度人脸验证
- **实时视频流处理**: 摄像头实时预览，定时捕获帧进行人脸检测
- **网络时间同步**: 自动从网络获取准确时间，确保打卡记录可靠
- **TCP客户端**: 与服务端进行通信，提交请假申请
- **请假流程管理**: 完整的请假申请、审批流程
- **灵活的排班配置**: 支持配置多个上班/下班打卡时间点
- **跨平台支持**: 基于Qt开发，支持Windows、Linux等平台

## 系统架构

```
┌─────────────────────────────────────────────────────────────────┐
│                     Attendance System                          │
├─────────────────────────────────────────────────────────────────┤
│  Client端 (员工使用)                    Server端 (管理员使用)   │
│  ┌─────────────┐                       ┌─────────────┐        │
│  │ 考勤终端    │                       │ 管理界面    │        │
│  │ (人脸打卡)  │                       │ (审批管理)  │        │
│  └──────┬──────┘                       └──────┬──────┘        │
│         │                                      │               │
│  ┌──────▼──────┐                       ┌──────▼──────┐        │
│  │ 员工登录    │                       │ 管理员登录  │        │
│  │ 员工注册    │                       │ TCP服务器   │        │
│  └──────┬──────┘                       └──────┬──────┘        │
│         │                                      │               │
│         └──────────────┬───────────────────────┘               │
│                        ▼                                       │
│              ┌───────────────────┐                             │
│              │   TCP/IP 网络通信  │                            │
│              │   (JSON格式)      │                             │
│              └───────────────────┘                             │
└─────────────────────────────────────────────────────────────────┘
```

## 注意事项

1. 首次运行需要确保SeetaFace模型文件路径正确
2. 请确保摄像头设备正常工作
3. 数据库文件会在首次运行时自动创建
4. TCP服务器IP地址和端口需根据实际情况配置
5. 需要与服务端配合使用，服务端需提前启动

## 许可证

MIT License

## 配套项目

服务端项目：[attendance_server](https://github.com/your-repo/attendance_server)
