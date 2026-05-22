# 员工管理系统 (Server端)

基于 Qt 框架开发的员工管理系统服务器端应用，集成人脸识别、TCP网络通信和数据库管理功能。

## 功能特性

### 1. 用户认证模块
- **登录功能**：支持员工通过手机号和密码登录系统
- **注册功能**：新员工注册时需拍摄人脸照片进行人脸录入
- **人脸验证**：集成 SeetaFace 人脸识别引擎进行身份验证

### 2. 数据库管理
- **SQLite 数据库**：轻量级本地数据库存储
- **员工信息表**：存储姓名、密码、手机号、员工ID、人脸ID、入职时间、人脸照片
- **考勤记录表**：自动为每个员工创建打卡记录表格
- **请假记录表**：自动为每个员工创建请假记录表格

### 3. TCP 服务器模块
- **网络通信**：支持多客户端同时连接（最大300个挂起连接）
- **请假审批**：接收客户端请假申请并进行审批处理
- **JSON协议**：统一使用 JSON 格式进行数据通信

### 4. 可视化界面
- **登录界面**：支持密码显示/隐藏切换
- **注册界面**：集成摄像头拍照功能
- **管理界面**：请假管理和员工管理双页面切换

## 项目结构

```
server1/
├── server1/                      # 主源码目录
│   ├── resources/                # 资源文件
│   │   ├── face/                 # 人脸照片示例
│   │   ├── bg3.png               # 背景图片
│   │   ├── c_eye.png             # 密码隐藏图标
│   │   ├── o_eye.png             # 密码显示图标
│   │   └── *.jpg                 # 界面图片资源
│   ├── background.qrc            # Qt 资源文件
│   ├── login_window.cpp/.h/.ui   # 登录窗口
│   ├── logup_dialog.cpp/.h/.ui   # 注册对话框
│   ├── tcp_communication_window.cpp/.h/.ui  # TCP通信窗口
│   ├── main.cpp                  # 程序入口
│   └── server1.pro               # Qt 项目配置文件
├── .vscode/                      # VS Code 配置
├── build/                        # 构建输出目录(忽略)
└── README.md                     # 项目说明文档
```

## 技术栈

- **框架**：Qt 5.14.2 (Qt Widgets)
- **编译器**：MinGW 64-bit
- **数据库**：SQLite (Qt SQL模块)
- **人脸识别**：SeetaFace 引擎
- **图像处理**：OpenCV 4.5.2
- **网络通信**：Qt Network (TCP/IP)

## 依赖配置

### OpenCV 配置
```plaintext
INCLUDEPATH += E:\yueqian_projects\Qt_projects\openCV\opencv-seetaface-qt-mingw\opencv452\include
LIBS += E:\yueqian_projects\Qt_projects\openCV\opencv-seetaface-qt-mingw\opencv452\x64\mingw\lib\libopencv*
```

### SeetaFace 配置
```plaintext
INCLUDEPATH += E:\yueqian_projects\Qt_projects\openCV\opencv-seetaface-qt-mingw\SeetaFace\include
LIBS += E:\yueqian_projects\Qt_projects\openCV\opencv-seetaface-qt-mingw\SeetaFace\lib\libSeeta*
```

## 构建方法

### 环境要求
- Qt 5.14.2 或更高版本
- MinGW 64-bit 编译器
- OpenCV 4.5.2 (已编译)
- SeetaFace 引擎

### 编译步骤

1. **打开项目**
```bash
qtcreator server1/server1.pro
```

2. **配置构建**
- 选择构建套件：Desktop Qt 5.14.2 MinGW 64-bit
- 确保 INCLUDEPATH 和 LIBS 路径正确指向 OpenCV 和 SeetaFace

3. **编译运行**
```bash
cd build
qmake ../server1/server1.pro
make
./debug/server1.exe
```

## 使用说明

### 1. 注册新员工
1. 点击"注册"按钮进入注册界面
2. 选择摄像头并打开
3. 拍摄人脸照片
4. 填写姓名、密码、手机号
5. 点击"提交"完成注册

### 2. 员工登录
1. 输入手机号和密码
2. 点击"登录"按钮
3. 验证成功后进入管理界面

### 3. 请假管理
1. 在管理界面点击"请假管理"
2. 查看客户端发送的请假申请
3. 点击申请查看详情
4. 选择"批准"或"驳回"处理申请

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

## 许可证

MIT License

## 贡献

欢迎提交 Issue 和 Pull Request！
