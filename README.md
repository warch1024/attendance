# Attendance 人脸识别考勤系统 (Server端)

基于Qt5和SeetaFace的人脸识别考勤管理系统服务器端，支持员工信息管理、人脸验证、TCP网络通信和请假审批等功能。

## 项目结构

```
attendance_server/
├── server1/                          # 主项目目录
│   ├── main.cpp                     # 程序入口
│   ├── server1.pro                  # Qt项目配置文件
│   ├── login_window.*               # 管理员登录窗口
│   ├── logup_dialog.*               # 员工注册对话框（新员工注册+人脸录入）
│   ├── tcp_communication_window.*   # TCP服务器通信窗口（管理客户端连接）
│   ├── resources/                   # 资源文件目录
│   │   ├── face/                   # 人脸照片目录
│   │   └── *.png/jpg               # 背景图、图标等资源
│   └── background.qrc              # Qt资源编译文件
├── build/                           # 构建目录
└── .vscode/                        # VSCode配置目录
```

## 功能模块

### 1. 登录窗口 (Login Window)
- 管理员账号密码登录
- 密码显示/隐藏切换（眼睛图标）
- 登录验证成功后跳转管理界面

### 2. 注册窗口 (Signup Dialog)
- 新员工注册功能
- 摄像头实时预览
- 拍照采集人脸照片
- 将人脸照片存入数据库并注册到人脸识别引擎
- 获取网络时间作为入职时间

### 3. TCP服务器模块 (TCP Server)
- 支持多客户端同时连接（最大300个挂起连接）
- 接收客户端请假申请
- 发送审批结果给客户端
- 使用JSON格式进行数据通信

### 4. 管理界面 (Management Interface)
- **请假管理**：查看和审批员工请假申请
- **员工管理**：查看和管理员工信息
- **双页面切换**：支持请假管理和员工管理页面切换

## 技术栈

| 类别 | 技术 |
|------|------|
| GUI框架 | Qt5 (Qt Widgets) |
| 人脸识别 | SeetaFace 2.0 |
| 图像处理 | OpenCV 4.5.2 |
| 数据库 | SQLite |
| 通信协议 | TCP/IP |
| 数据格式 | JSON |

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

修改 `server1/server1.pro` 中的INCLUDEPATH和LIBS路径，指向本地SeetaFace和OpenCV的安装位置：

```
INCLUDEPATH += your_path/SeetaFace/include
INCLUDEPATH += your_path/opencv452/include
LIBS += your_path/SeetaFace/lib/libSeeta*.a
LIBS += your_path/opencv452/x64/mingw/lib/libopencv*.a
```

### 3. 编译项目

```bash
cd server1
qmake server1.pro
mingw32-make
```

或在Qt Creator中直接打开 `server1.pro` 并运行。

### 4. 运行程序

编译成功后，可执行文件位于构建目录的debug或release文件夹中：

```bash
./build/debug/server1.exe
```

运行前请确保：
- 数据库文件 `employee_info.db` 位于程序同目录
- SeetaFace模型文件位于指定路径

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

- **人脸识别验证**: 采用中科院SeetaFace引擎，支持高精度人脸验证
- **TCP服务器**: 支持多客户端并发连接
- **数据库管理**: SQLite轻量级数据库，自动创建员工考勤和请假记录表
- **请假审批流程**: 完整的请假申请接收和审批处理流程
- **跨平台支持**: 基于Qt开发，支持Windows、Linux等平台

## 注意事项

1. 首次运行需要确保SeetaFace模型文件路径正确
2. 请确保摄像头设备正常工作（注册员工时需要）
3. 数据库文件会在首次运行时自动创建
4. TCP服务器默认端口需根据实际情况配置

## 许可证

MIT License
