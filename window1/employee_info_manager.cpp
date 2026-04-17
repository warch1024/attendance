#include "employee_info_manager.h"
#include "qapplication.h"
#include "ui_employee_info_manager.h"
#include "qglobal.h"
#include <QDebug>
#include <QTimeEdit>
#include <QTime>
#include <QSettings>
#include <QDateEdit>
#include <QComboBox>
#include <QLineEdit>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QStandardItemModel>
#include <QHeaderView>
#include <QMessageBox>
#include <QCamera>
#include <QCameraImageCapture>
#include <QCameraInfo>
#include <QSqlQuery>
#include <QSqlError>
#include <QPixmap>
#include <QBuffer>

EmployeeInfoManager::EmployeeInfoManager(QWidget *parent, QString logined_ID) :  //构造函数，初始化父类QMainWindow和成员变量ui
    QMainWindow(parent),
    ui(new Ui::EmployeeInfoManager){
    ui->setupUi(this);
    this->logined_ID = logined_ID; // 记录登录员工的ID
    this->mainWindow = qobject_cast<MainWindow*>(parent);//   获取父窗口的指针
    this->setAttribute(Qt::WA_DeleteOnClose);
    
    // 初始化相机和图像捕获对象
    camera = nullptr;
    imageCapture = nullptr;
    
   this->init_clock_in_out_table();
   this->init_leave_application_table();
   this->init_camera();
   this->init_mutex_button();
   this->init_vacation_rules_table();
    if (this->logined_ID =="E1") {
        ui->stackedWidget->setCurrentIndex(2);//年假规则页
        ui->pushButton_leave_page->setEnabled(false);
        ui->pushButton_self_info_mt_page->setEnabled(false);
    }
}

EmployeeInfoManager::~EmployeeInfoManager()  //析构函数，释放成员变量ui占用的内存
{
    delete ui; // 最后删除UI对象
    // 现在可以安全地删除对象
}
//初始化互斥按钮，切换stackwidget
void EmployeeInfoManager::init_mutex_button(){
    // 1. 创建按钮组
    this->switch_page_btnGroup = new QButtonGroup(this);
    // 2. 设置互斥（必须！只能选一个）
    this->switch_page_btnGroup->setExclusive(true);

    // 3. 把你界面上的按钮全部加进去
    this->switch_page_btnGroup->addButton(ui->pushButton_leave_page, 0);  // 按钮1，ID=0,请假按钮
    this->switch_page_btnGroup->addButton(ui->pushButton_self_info_mt_page, 1);  // 按钮3，ID=1,个人信息按钮
    ui->pushButton_leave_page->setCheckable(true);
    ui->pushButton_self_info_mt_page->setCheckable(true);
    // 点击切换页面
    connect(ui->pushButton_leave_page, &QPushButton::clicked, this, [=](int id) {
        ui->stackedWidget->setCurrentIndex(0);//请假页
    });
    connect(ui->pushButton_self_info_mt_page, &QPushButton::clicked, this, [=](int id) {
        ui->stackedWidget->setCurrentIndex(1);//个人信息页
    });
}
//初始化请假申请表格
void EmployeeInfoManager::init_leave_application_table(){
    // 初始化请假申请表格
    ui->tableWidget_leave_application->setColumnCount(6);
    ui->tableWidget_leave_application->setHorizontalHeaderLabels({"类型", "开始日期", "开始时间",
         "结束日期", "结束时间", "请假原因"});
    
    // 设置列宽调整模式
    ui->tableWidget_leave_application->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents); // 类型
    ui->tableWidget_leave_application->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents); // 开始日期
    ui->tableWidget_leave_application->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents); // 结束日期
    ui->tableWidget_leave_application->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents); // 开始时间
    ui->tableWidget_leave_application->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents); // 结束时间
    ui->tableWidget_leave_application->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Stretch); // 请假原因（拉伸填充）
    
    // 添加一行默认的请假申请条目
    // this->on_pushButton_add_leave_application_tab_row_clicked();
    ui->pushButton_del_leave_application_tab_row->setEnabled(false);// 禁用删除按钮
}
//初始化请假单数据库表格


//初始化打卡时间规则的表格
void EmployeeInfoManager::init_clock_in_out_table(){
    ui->tableWidget_clock_in_out_table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    // 初始化打卡时间规则表格
    ui->tableWidget_clock_in_out_table->setColumnCount(4);
    ui->tableWidget_clock_in_out_table->setHorizontalHeaderLabels({"上班打卡时间", "下班打卡时间",
         "午休开始时间", "午休结束时间"});
    //增加1行打卡时间规则的表格行
    this->on_pushButton_add_clock_in_out_row_clicked();
    // this->on_pushButton_add_clock_in_out_row_clicked();
    ui->pushButton_add_clock_in_out_row->setEnabled(false);// 禁用添加按钮
}

//返回登录窗口
void EmployeeInfoManager::on_pushButtonBacklogin_clicked()
{
    // 先关闭窗口并显示父窗口（在删除任何对象之前）
    if (QWidget *parent = QWidget::parentWidget()) {
        parent->show(); // 再显示父窗口
        this->close();  // 先关闭当前窗口
    }
}

//老板配置，保存打卡时间规则
void EmployeeInfoManager::on_pushButton_save_clock_in_out_table_clicked()
{
    // 获取表格行数
    int rowCount = ui->tableWidget_clock_in_out_table->rowCount();
    
    // 创建QSettings对象，保存到配置文件
    QSettings settings(QApplication::applicationDirPath() + "/clock_in_out_config.ini", QSettings::IniFormat);
    settings.beginGroup("ClockInOutTimes");
    
    // 清除旧的配置
    settings.remove("");
    
    // 遍历表格，保存每个时间编辑控件的值
    for (int row = 0; row < rowCount; ++row) {
        // 获取上班时间
        // 获取午休开始时间
        QTimeEdit *breakStartTimeEdit = qobject_cast<QTimeEdit*>(ui->tableWidget_clock_in_out_table->cellWidget(row, 2));
        // 获取午休结束时间
        QTimeEdit *breakEndTimeEdit = qobject_cast<QTimeEdit*>(ui->tableWidget_clock_in_out_table->cellWidget(row, 3));
        // 获取上班时间
        QTimeEdit *clockInEdit = qobject_cast<QTimeEdit*>(ui->tableWidget_clock_in_out_table->cellWidget(row, 0));
        // 获取下班时间
        QTimeEdit *clockOutEdit = qobject_cast<QTimeEdit*>(ui->tableWidget_clock_in_out_table->cellWidget(row, 1));
        
        if (clockInEdit && clockOutEdit && breakStartTimeEdit && breakEndTimeEdit) {
            QString clockInTime = clockInEdit->time().toString("HH:mm:ss");
            QString clockOutTime = clockOutEdit->time().toString("HH:mm:ss");
            QString breakStartTime = breakStartTimeEdit->time().toString("HH:mm:ss");
            QString breakEndTime = breakEndTimeEdit->time().toString("HH:mm:ss");
            
            // 保存到配置文件
            settings.setValue(QString("Row%1_ClockIn").arg(row), clockInTime);
            settings.setValue(QString("Row%1_ClockOut").arg(row), clockOutTime);
            settings.setValue(QString("Row%1_BreakStartTime").arg(row), breakStartTime);
            settings.setValue(QString("Row%1_BreakEndTime").arg(row), breakEndTime);
        }
    }
    settings.endGroup();
    settings.sync(); // 确保立即写入文件
    qDebug() << "打卡时间配置已保存到 " << QApplication::applicationDirPath() + "/clock_in_out_config.ini";
    // 清空表格
    ui->tableWidget_clock_in_out_table->clearContents();
    ui->tableWidget_clock_in_out_table->setRowCount(0);
}
//在表格中添加一行打卡时间规则
void EmployeeInfoManager::on_pushButton_add_clock_in_out_row_clicked()
{
    // 获取当前表格的行数
    int currentRow = ui->tableWidget_clock_in_out_table->rowCount();
    // 插入新行
    ui->tableWidget_clock_in_out_table->insertRow(currentRow);
    // 创建时间编辑控件
    QTimeEdit *clockInTimeEdit = new QTimeEdit(this);   //qobject不可深拷贝，只能深拷贝指针，所以这里只能深拷贝指针，不能深拷贝对象，
    QTimeEdit *clockOutTimeEdit = new QTimeEdit(this);
    QTimeEdit *breakStartTimeEdit = new QTimeEdit(this);
    QTimeEdit *breakEndTimeEdit = new QTimeEdit(this);
    clockInTimeEdit->setTime(QTime::currentTime());
    clockOutTimeEdit->setTime(QTime::currentTime());
    breakStartTimeEdit->setTime(QTime::currentTime());
    breakEndTimeEdit->setTime(QTime::currentTime());
    // 设置控件到表格单元格
    ui->tableWidget_clock_in_out_table->setCellWidget(currentRow, 0, clockInTimeEdit);
    ui->tableWidget_clock_in_out_table->setCellWidget(currentRow, 1, clockOutTimeEdit);
    // 设置午休开始时间到表格单元格
    ui->tableWidget_clock_in_out_table->setCellWidget(currentRow, 2, breakStartTimeEdit);
    // 设置午休结束时间到表格单元格
    ui->tableWidget_clock_in_out_table->setCellWidget(currentRow, 3, breakEndTimeEdit);
    
    qDebug() << "添加了新的打卡时间规则表格行，当前行数: " << ui->tableWidget_clock_in_out_table->rowCount();
}



//在表格中添加一行请假申请条目
void EmployeeInfoManager::on_pushButton_add_leave_application_tab_row_clicked()
{
    // 启用删除按钮
    if (ui->tableWidget_leave_application->rowCount() == 0) {
        ui->pushButton_del_leave_application_tab_row->setEnabled(true);
        ui->tableWidget_leave_application->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Stretch); // 请假原因（拉伸填充）
    }
    // 获取当前表格的行数
    int currentRow = ui->tableWidget_leave_application->rowCount();
    // 插入新行
    ui->tableWidget_leave_application->insertRow(currentRow);
    // 创建请假类型选择控件
    QComboBox *leaveTypeCombo = new QComboBox(this);
    leaveTypeCombo->addItem("病假");
    leaveTypeCombo->addItem("年假");
    leaveTypeCombo->addItem("事假");
    leaveTypeCombo->addItem("其他");
    
    // 创建开始日期控件
    QDateEdit *startDateEdit = new QDateEdit(this);
    startDateEdit->setDate(QDate::currentDate());
    startDateEdit->setCalendarPopup(true);
    startDateEdit->setDisplayFormat("yyyy-MM-dd");
    // 创建开始时间控件
    QTimeEdit *startTimeEdit = new QTimeEdit(this);
    startTimeEdit->setTime(QTime::currentTime());
    startTimeEdit->setDisplayFormat("HH:mm");
    
    // 创建结束日期控件
    QDateEdit *endDateEdit = new QDateEdit(this);
    endDateEdit->setDate(QDate::currentDate());
    endDateEdit->setCalendarPopup(true);
    endDateEdit->setDisplayFormat("yyyy-MM-dd");
    // 创建结束时间控件
    QTimeEdit *endTimeEdit = new QTimeEdit(this);
    endTimeEdit->setTime(QTime::currentTime());
    endTimeEdit->setDisplayFormat("HH:mm");
    
    // 创建请假理由输入控件
    ExpandingTextEdit *reasonEdit = new ExpandingTextEdit(this);
    reasonEdit->setPlaceholderText("请输入请假理由");
    reasonEdit->setTableWidget(ui->tableWidget_leave_application, currentRow);  // 设置所在的表格和行号
    
    // 设置控件到表格
    ui->tableWidget_leave_application->setCellWidget(currentRow, 0, leaveTypeCombo);
    ui->tableWidget_leave_application->setCellWidget(currentRow, 1, startDateEdit);
    ui->tableWidget_leave_application->setCellWidget(currentRow, 2, startTimeEdit);
    ui->tableWidget_leave_application->setCellWidget(currentRow, 3, endDateEdit);
    ui->tableWidget_leave_application->setCellWidget(currentRow, 4, endTimeEdit);
    ui->tableWidget_leave_application->setCellWidget(currentRow, 5, reasonEdit);
    
    qDebug() << "添加了新的请假申请行，当前行数: " << ui->tableWidget_leave_application->rowCount();
}

//删除最新的一行请假申请条目
void EmployeeInfoManager::on_pushButton_del_leave_application_tab_row_clicked()
{
    // 获取当前表格的行数
    int currentRow = ui->tableWidget_leave_application->rowCount() - 1;
    // 删除最新的一行
    ui->tableWidget_leave_application->removeRow(currentRow);
    // 如果删除后表格为空，禁用删除按钮
    if (ui->tableWidget_leave_application->rowCount() == 0) {
        ui->pushButton_del_leave_application_tab_row->setEnabled(false);
    }
}

//查询请假记录
void EmployeeInfoManager::on_pushButton_leave_hsitory_query_clicked()
{
    // 清空表格
    // 删除旧模型
    QStandardItemModel *oldModel = qobject_cast<QStandardItemModel*>(ui->tableView_leave_history_record->model());
    if (oldModel) {
        delete oldModel;
    }
    //查询当年的请假记录
    QJsonObject leave_records = this->mainWindow->query_leave_records(this->logined_ID);
    if (!leave_records.isEmpty()) {
        // 获取请假记录数组
        QJsonArray records_array = leave_records["records"].toArray();
        
        // 创建模型
        QStandardItemModel *model = new QStandardItemModel(this);
        model->setColumnCount(6); // 设置列数
        model->setHorizontalHeaderLabels({"请假类型", "开始日期", "开始时间", "结束日期", "结束时间",
             "请假原因"});
        
        // 填充数据
        for (auto record_ref : records_array) {
            QJsonObject record = record_ref.toObject();
            
            QStandardItem *item_leave_type = new QStandardItem(record["leave_type"].toString());
            QStandardItem *item_start_date = new QStandardItem(record["start_date"].toString());
            QStandardItem *item_start_time = new QStandardItem(record["start_time"].toString());
            QStandardItem *item_end_date = new QStandardItem(record["end_date"].toString());
            QStandardItem *item_end_time = new QStandardItem(record["end_time"].toString());
            QStandardItem *item_reason = new QStandardItem(record["reason"].toString());
            
            model->appendRow({item_leave_type, item_start_date, item_start_time, item_end_date,
                 item_end_time, item_reason});
        }
        
        // 设置模型到tableView
        ui->tableView_leave_history_record->setModel(model);
        // 设置前5列宽度为140px
        for (int i = 0; i < 5; ++i) {
            ui->tableView_leave_history_record->setColumnWidth(i, 100);
        }
        // 设置最后一列（请假原因）拉伸填充剩余空间
        ui->tableView_leave_history_record->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Stretch);
        
        qDebug() << "查询到" << records_array.size() << "条请假记录";
    } else {
        qDebug() << "未查询到请假记录";
    }
}
//提交请假单条目
void EmployeeInfoManager::on_pushButton_submit_leave_application_clicked()
{
    QJsonArray leave_records_array;
    
    // 获取表格的行数
    int rowCount = ui->tableWidget_leave_application->rowCount();
    
    // 检查日期是否有重复（重叠）
    for (int i = 0; i < rowCount; ++i) {
        // 获取第i行的开始和结束日期
        QDateEdit *startDateEdit_i = qobject_cast<QDateEdit*>(ui->tableWidget_leave_application->cellWidget(i, 1));
        QDateEdit *endDateEdit_i = qobject_cast<QDateEdit*>(ui->tableWidget_leave_application->cellWidget(i, 3));
        
        if (!startDateEdit_i || !endDateEdit_i) continue;
        
        QDate startDate_i = startDateEdit_i->date();
        QDate endDate_i = endDateEdit_i->date();
        
        // 与后面的行进行比较
        for (int j = i + 1; j < rowCount; ++j) {
            QDateEdit *startDateEdit_j = qobject_cast<QDateEdit*>(ui->tableWidget_leave_application->cellWidget(j, 1));
            QDateEdit *endDateEdit_j = qobject_cast<QDateEdit*>(ui->tableWidget_leave_application->cellWidget(j, 3));
            
            if (!startDateEdit_j || !endDateEdit_j) continue;
            
            QDate startDate_j = startDateEdit_j->date();
            QDate endDate_j = endDateEdit_j->date();
            
            // 检查日期是否重叠
            // 两个日期段重叠的条件：(StartA <= EndB) AND (EndA >= StartB)
            if (startDate_i <= endDate_j && endDate_i >= startDate_j) {
                QMessageBox::warning(this, "警告", 
                    QString("第 %1 行和第 %2 行的请假日期有重叠，请修改后重试！").arg(i + 1).arg(j + 1));
                return; // 取消提交
            }
        }
    }
    
    // 遍历每一行
    for (int row = 0; row < rowCount; ++row) {
        // 获取请假类型控件
        QComboBox *leaveTypeCombo = qobject_cast<QComboBox*>(ui->tableWidget_leave_application->cellWidget(row, 0));
        // 获取开始日期控件
        QDateEdit *startDateEdit = qobject_cast<QDateEdit*>(ui->tableWidget_leave_application->cellWidget(row, 1));
        // 获取开始时间控件
        QTimeEdit *startTimeEdit = qobject_cast<QTimeEdit*>(ui->tableWidget_leave_application->cellWidget(row, 2));
        // 获取结束日期控件
        QDateEdit *endDateEdit = qobject_cast<QDateEdit*>(ui->tableWidget_leave_application->cellWidget(row, 3));
        // 获取结束时间控件
        QTimeEdit *endTimeEdit = qobject_cast<QTimeEdit*>(ui->tableWidget_leave_application->cellWidget(row, 4));
        // 获取请假理由控件
        ExpandingTextEdit *reasonEdit = qobject_cast<ExpandingTextEdit*>(ui->tableWidget_leave_application->cellWidget(row, 5));
        
        // 检查控件是否存在
        if (leaveTypeCombo && startDateEdit && startTimeEdit && endDateEdit && endTimeEdit && reasonEdit) {
            // 创建单个请假记录的JSON对象
            QJsonObject leave_record;
            leave_record["leave_type"] = QString::fromUtf8(leaveTypeCombo->currentText().toUtf8());
            leave_record["start_date"] = startDateEdit->date().toString("yyyy-MM-dd");
            leave_record["start_time"] = startTimeEdit->time().toString("HH:mm");
            leave_record["end_date"] = endDateEdit->date().toString("yyyy-MM-dd");
            leave_record["end_time"] = endTimeEdit->time().toString("HH:mm");
            leave_record["reason"] = reasonEdit->toPlainText();
            
            // 将记录添加到数组中
            leave_records_array.append(leave_record);
        }
    }
    
    // 创建最终的JSON对象
    QJsonObject leave_records;
    leave_records["employee_id"] = this->logined_ID;
    leave_records["records"] = leave_records_array;
    
    // 输出JSON对象用于调试
    QJsonDocument doc(leave_records);
    qDebug() << "请假申请JSON:" << doc.toJson(QJsonDocument::Compact);
    
    // 调用插入函数
    this->mainWindow->insert_leave_records(this->logined_ID, leave_records, "pending");
}
//初始化年假规则
void EmployeeInfoManager::init_vacation_rules_table(){
    // 初始化年假规则表格
    ui->tableWidget_vacation_rules->setColumnCount(3);
    ui->tableWidget_vacation_rules->setHorizontalHeaderLabels({"初始额度", "增长尺度", "最大额度"});
    for (int i = 0; i < 3; ++i) {
        ui->tableWidget_vacation_rules->setColumnWidth(i, 100);
    }
    // 增加1行年假规则的表格行
    ui->tableWidget_vacation_rules->insertRow(0);
    QLineEdit *initialQuotaEdit = new QLineEdit(this);
    QLineEdit *growthScaleEdit = new QLineEdit(this);
    QLineEdit *maxQuotaEdit = new QLineEdit(this);
    initialQuotaEdit->setPlaceholderText("初始额度");
    growthScaleEdit->setPlaceholderText("增长尺度");
    maxQuotaEdit->setPlaceholderText("最大额度");
    // 设置控件到表格
    ui->tableWidget_vacation_rules->setCellWidget(0, 0, initialQuotaEdit);
    ui->tableWidget_vacation_rules->setCellWidget(0, 1, growthScaleEdit);  // 设置所在的表格和行号
    ui->tableWidget_vacation_rules->setCellWidget(0, 2, maxQuotaEdit);  // 设置所在的表格和行号
}
//保存年假规则
void EmployeeInfoManager::on_pushButton_save_vacation_rules_clicked()
{
    // 获取年假规则配置文件的完整路径
    QString configFilePath = QApplication::applicationDirPath() + "/vacation_rules_config.ini";
    // 创建QSettings对象用于写入INI文件
    QSettings settings(configFilePath, QSettings::IniFormat);
    // 获取表格行数
    int rowCount = ui->tableWidget_vacation_rules->rowCount();
    // 遍历每一行，读取年假规则
    for (int row = 0; row < rowCount; ++row) {
        // 获取初始额度控件
        QLineEdit *initialQuotaEdit = qobject_cast<QLineEdit*>(ui->tableWidget_vacation_rules->cellWidget(row, 0));
        // 获取增长尺度控件
        QLineEdit *growthScaleEdit = qobject_cast<QLineEdit*>(ui->tableWidget_vacation_rules->cellWidget(row, 1));
        // 获取最大额度控件
        QLineEdit *maxQuotaEdit = qobject_cast<QLineEdit*>(ui->tableWidget_vacation_rules->cellWidget(row, 2));
        
        if (initialQuotaEdit && growthScaleEdit && maxQuotaEdit) {
            // 读取值
            QString initialQuota = initialQuotaEdit->text();
            QString growthScale = growthScaleEdit->text();
            QString maxQuota = maxQuotaEdit->text();
            
            // 保存到INI文件
            settings.beginGroup(QString("VacationRule_%1").arg(row));
            settings.setValue("initial_quota", initialQuota);
            settings.setValue("growth_scale", growthScale);
            settings.setValue("max_quota", maxQuota);
            
            settings.endGroup();
            
            qDebug() << "保存年假规则行" << row << ": 初始额度=" << initialQuota << ", 增长尺度=" << growthScale
             << ", 最大额度=" << maxQuota;
        }
    }
    // 同步写入磁盘
    settings.sync();
    
    if (settings.status() == QSettings::NoError) {
        qDebug() << "年假规则保存成功:" << configFilePath;
        QMessageBox::information(this, "提示", "年假规则保存成功");
    } else {
        qDebug() << "年假规则保存失败";
        QMessageBox::warning(this, "错误", "年假规则保存失败");
    }
}
//假期余额查询
void EmployeeInfoManager::on_pushButton_leave_quota_quary_clicked()
{

    // 获取入职时间
    QDateTime hire_time = this->mainWindow->get_hire_time(this->logined_ID);
    
    // 读取年假规则配置文件
    QString configFilePath = QApplication::applicationDirPath() + "/vacation_rules_config.ini";
    QSettings settings(configFilePath, QSettings::IniFormat);
    
    // 获取年假规则（假设只有一个规则）
    int initial_quota = 0; // 初始额度（天）
    int growth_scale = 0;  // 增长尺度（天/年）
    int max_quota = 0; // 最大额度（天）
    
    settings.beginGroup("VacationRule_0");
    if (settings.contains("initial_quota")) {
        initial_quota = settings.value("initial_quota").toInt();
    }
    if (settings.contains("growth_scale")) {
        growth_scale = settings.value("growth_scale").toInt();
    }
    if (settings.contains("max_quota")) {
        max_quota = settings.value("max_quota").toInt();
    }
    settings.endGroup();
    
    // 计算司龄（年）
    int years_of_service = hire_time.daysTo(this->mainWindow->get_date_time()) / 365;
    if (years_of_service < 0) years_of_service = 0;
    
    // 计算年假总额度（天）
    int annual_quota = initial_quota + (years_of_service * growth_scale);
    if (annual_quota > max_quota) { //设置最大额度
        annual_quota = max_quota;
    }
    // 解析工作时间规则
    QString clock_in_out_configFilePath = QApplication::applicationDirPath() + "/clock_in_out_config.ini";
    QSettings clock_in_out_config(clock_in_out_configFilePath, QSettings::IniFormat);
    // 查询本年度的请假记录
    QJsonObject leave_records = this->mainWindow->query_leave_records(this->logined_ID);
    // 计算本年度已请假时间
    QJsonArray records_array = leave_records["records"].toArray();
    int leave_days = 0;
    int leave_hours = 0;
    //计算在内本年度的总请假时间
    for (int i = 0; i < records_array.size(); ++i) {//遍历年度的请假记录
        QJsonObject record = records_array[i].toObject();
        // 获取请假开始和结束时间
        QString start_date_str = record["start_date"].toString();
        QString start_time_str = record["start_time"].toString();
        QString end_date_str = record["end_date"].toString();
        QString end_time_str = record["end_time"].toString();
        // 合成日期时间
        QDateTime leave_start = QDateTime::fromString(start_date_str + " " + start_time_str, "yyyy-MM-dd HH:mm");
        QDateTime leave_end = QDateTime::fromString(end_date_str + " " + end_time_str, "yyyy-MM-dd HH:mm");
        
        // 解析此条假条的请假时间
        std::pair<int, QTime> leave_time = this->parse_leave_work_time(leave_start, leave_end,
             clock_in_out_config);
        // 计算请假时长（秒）
        leave_days += leave_time.first;
        leave_hours += leave_time.second.hour() + leave_time.second.minute() / 60.0;
    }
    //解析工作日时间规则
    // 从配置文件读取请假时间规则
    QString clockInTimeStr = clock_in_out_config.value("Row0_ClockIn", "09:00:00").toString();
    QString clockOutTimeStr = clock_in_out_config.value("Row0_ClockOut", "18:00:00").toString();
    QString breakStartTimeStr = clock_in_out_config.value("Row0_BreakStartTime", "12:00:00").toString();
    QString breakEndTimeStr = clock_in_out_config.value("Row0_BreakEndTime", "13:00:00").toString();
    
    // 解析工作时间规则
    QTime work_start = QTime::fromString(clockInTimeStr, "HH:mm:ss");
    QTime work_end = QTime::fromString(clockOutTimeStr, "HH:mm:ss");
    QTime break_start = QTime::fromString(breakStartTimeStr, "HH:mm:ss");
    QTime break_end = QTime::fromString(breakEndTimeStr, "HH:mm:ss");
    // 计算工作日时长（小时）
    int work_hours = work_end.hour() - work_start.hour() - (break_end.hour() - break_start.hour());

    // 计算剩余带薪假（天）
    int remaining_days = annual_quota - leave_days, remaining_hours = 0;
    if (remaining_days < 0) remaining_days = 0;
    if(leave_hours > 0){
        remaining_days--;
        remaining_hours = work_hours - leave_hours;
    }
    
    // 设置表格模型
    QStandardItemModel *model = new QStandardItemModel(this);
    model->setColumnCount(2);
    model->setHorizontalHeaderLabels({"已请假", "剩余带薪假"});
    
    // 添加数据行
    QString leaveStr = QString("%1天%2小时").arg(leave_days).arg(leave_hours);
    QString remainingStr = QString("%1天%2小时").arg(remaining_days).arg(remaining_hours);
    
    QStandardItem *item_leave = new QStandardItem(leaveStr);
    QStandardItem *item_remaining = new QStandardItem(remainingStr);
    model->appendRow({item_leave, item_remaining});
    
    // 删除旧模型并设置新模型
    QStandardItemModel *oldModel = qobject_cast<QStandardItemModel*>(ui->tableView_quota_quary_result->model());
    if (oldModel) {
        delete oldModel;
    }
    ui->tableView_quota_quary_result->setModel(model);
    
    // 设置列宽
    ui->tableView_quota_quary_result->setColumnWidth(0, 150);
    ui->tableView_quota_quary_result->setColumnWidth(1, 150);
    
    qDebug() << "年假余额查询完成: 已请假=" << leaveStr << ", 剩余=" << remainingStr;
}

//解析请假时间，计算请假时长（排除周六日）
std::pair<int, QTime> EmployeeInfoManager::parse_leave_work_time(QDateTime leave_time, QDateTime back_date, const QSettings&
     clock_in_out_config){//解析请假时间，计算请假时长（排除周六日）
    // 从配置文件读取请假时间规则
    QString clockInTimeStr = clock_in_out_config.value("Row0_ClockIn", "09:00:00").toString();
    QString clockOutTimeStr = clock_in_out_config.value("Row0_ClockOut", "18:00:00").toString();
    QString breakStartTimeStr = clock_in_out_config.value("Row0_BreakStartTime", "12:00:00").toString();
    QString breakEndTimeStr = clock_in_out_config.value("Row0_BreakEndTime", "13:00:00").toString();
    
    // 解析工作时间
    QTime work_start = QTime::fromString(clockInTimeStr, "HH:mm:ss");
    QTime work_end = QTime::fromString(clockOutTimeStr, "HH:mm:ss");
    QTime break_start = QTime::fromString(breakStartTimeStr, "HH:mm:ss");
    QTime break_end = QTime::fromString(breakEndTimeStr, "HH:mm:ss");
    
    int total_leave_work_seconds = 0; // 总请假工作秒数
    
    QDateTime current = leave_time;
    
    while (current <= back_date) {
        // 判断是否是工作日（周一到周五，dayOfWeek: 1=周一, 7=周日）
        if (current.date().dayOfWeek() >= 1 && current.date().dayOfWeek() <= 5) {
            // 计算这一天的有效工作小时数
            QDateTime day_start(current.date(), work_start);
            QDateTime day_end(current.date(), work_end);
            QDateTime break_start_dt(current.date(), break_start);
            QDateTime break_end_dt(current.date(), break_end);
            
            // 计算这一天的实际请假工作时长
            int seconds_in_day = 0;
            
            if (current == leave_time && current.date() == back_date.date()) {
                // 同一天的情况：计算从请假时间到返回时间的工作时长（排除午休）
                QDateTime effective_start = (current.time() > work_start) ? current : day_start;
                QDateTime effective_end = (back_date.time() < work_end) ? back_date : day_end;
                
                if (effective_start < effective_end) {
                    seconds_in_day = effective_start.secsTo(effective_end);
                    // 减去午休时间（如果跨越了午休时间）
                    if (effective_start < break_start_dt && effective_end > break_end_dt) {
                        seconds_in_day -= break_start.secsTo(break_end);
                    }
                }
            } else if (current == leave_time) {
                // 请假的第一天：从请假时间到当天工作结束（排除午休）
                if (current.time() >= work_start && current.time() <= work_end) {
                    seconds_in_day = current.secsTo(day_end);
                    // 减去午休时间（如果跨越了午休时间）
                    if (current.time() < break_start && current.time() <= break_end) {
                        seconds_in_day -= break_start.secsTo(break_end);
                    }
                } else if (current.time() < work_start) {
                    seconds_in_day = day_start.secsTo(day_end) - break_start.secsTo(break_end);
                }
            } else if (current.date() == back_date.date()) {
                // 请假的最后一天：从当天工作开始到返回时间（排除午休）
                if (back_date.time() >= work_start && back_date.time() <= work_end) {
                    seconds_in_day = day_start.secsTo(back_date);
                    // 减去午休时间（如果跨越了午休时间）
                    if (back_date.time() > break_end) {
                        seconds_in_day -= break_start.secsTo(break_end);
                    }
                } else if (back_date.time() > work_end) {
                    seconds_in_day = day_start.secsTo(day_end) - break_start.secsTo(break_end);
                }
            } else {
                // 中间的整天：按全天计算（排除午休）
                seconds_in_day = day_start.secsTo(day_end) - break_start.secsTo(break_end);
            }
            
            if (seconds_in_day < 0) seconds_in_day = 0;
            total_leave_work_seconds += seconds_in_day;
        }
        
        // 移动到下一天
        current = QDateTime(current.date().addDays(1), work_start);
    }
    int work_seconds_day = work_start.secsTo(work_end) - (break_start.secsTo(break_end));//工作日的工作秒数
    qDebug() << "工作日的工作秒数:" << work_seconds_day/3600 << "小时";
    // 将总秒数转换为天、小时、分钟
    int days = total_leave_work_seconds / (work_seconds_day);//一天按照工作日的工作秒数计算
    int hours = (total_leave_work_seconds % (work_seconds_day)) / 3600;//小时按照工作日的工作秒数计算
    int minutes = ((total_leave_work_seconds % (work_seconds_day)) % 3600) / 60;//分钟按照工作日的工作秒数计算
    
    // 返回一个表示时长的 std::pair<int, QTime>（借用返回日期的日期部分）
    std::pair<int, QTime> result = {days, QTime(hours, minutes)};
    qDebug() << "请假工作时长:" << days << "天" << hours << "小时" << minutes << "分钟";
    qDebug() << "工作时间配置:" << work_start.toString() << "-" << work_end.toString() 
             << "午休:" << break_start.toString() << "-" << break_end.toString();
    
    return result;
}

//保存修改的用户信息到表格
void EmployeeInfoManager::on_pushButton_save_self_info_modify_clicked()
{
    // 获取修改后的值
    QString name = ui->tableWidget_self_info_modify->item(0, 1)->text();
    QString password = ui->tableWidget_self_info_modify->item(1, 1)->text();
    QString phone_number = ui->tableWidget_self_info_modify->item(2, 1)->text();
    // QString ID = ui->tableWidget_self_info_modify->item(3, 1)->text();
    
    // 更新数据库
    QSqlQuery query(this->mainWindow->employee_info_db);
    
    // 如果有捕获的照片，先保存照片
    // 更新数据库，不包括照片
    query.prepare("UPDATE employee_info SET name = ?, password = ?, phone_number = ? WHERE ID = ?");
    query.bindValue(0, name);
    query.bindValue(1, password);
    query.bindValue(2, phone_number);
    query.bindValue(3, this->logined_ID);
    
    qDebug() << "保存用户信息（无照片）";
    
    if (query.exec()) {
        qDebug() << "保存用户信息成功";
        QMessageBox::information(this, "提示", "用户信息保存成功！");
        
        // 清空捕获的照片
        this->capturedPhoto = QPixmap();
    } else {
        qDebug() << "保存用户信息失败:" << query.lastError().text();
        QMessageBox::warning(this, "错误", "用户信息保存失败！");
    }
}
//点击用户信息维护加载此用户的信息
void EmployeeInfoManager::on_pushButton_self_info_mt_page_clicked()
{
    // 查询当前登录用户的员工信息
    QSqlQuery query(this->mainWindow->employee_info_db);
    query.prepare("SELECT name, password, phone_number FROM employee_info WHERE ID = ?");
    query.bindValue(0, this->logined_ID);
    
    if (query.exec() && query.next()) {
        // 设置表格列数
        ui->tableWidget_self_info_modify->setColumnCount(2);
        ui->tableWidget_self_info_modify->setRowCount(4);
        
        // 设置表头
        ui->tableWidget_self_info_modify->setHorizontalHeaderLabels({"属性", "值"});
        ui->tableWidget_self_info_modify->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
        ui->tableWidget_self_info_modify->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
        
        // 填充数据（属性列为只读）
        QStringList labels = {"姓名", "密码", "手机号"};
        for (int i = 0; i < 3; ++i) {
            // 属性列
            QTableWidgetItem *labelItem = new QTableWidgetItem(labels[i]);
            labelItem->setFlags(labelItem->flags() & ~Qt::ItemIsEditable); // 只读
            ui->tableWidget_self_info_modify->setItem(i, 0, labelItem);
            
            // 值列
            QTableWidgetItem *valueItem = new QTableWidgetItem(query.value(i).toString());
            ui->tableWidget_self_info_modify->setItem(i, 1, valueItem);
        }
        
        qDebug() << "加载用户信息成功:" << this->logined_ID;
    } else {
        qDebug() << "加载用户信息失败:" << query.lastError().text();
        QMessageBox::warning(this, "错误", "加载用户信息失败！");
    }
}

//配置相机与拍照
void EmployeeInfoManager::init_camera(){
    // 获取可用相机列表
    QList<QCameraInfo> cameras = QCameraInfo::availableCameras();
    if (cameras.isEmpty()) {
        qDebug() << "没有找到可用的相机";
        QMessageBox::warning(this, "警告", "没有找到可用的相机！");
        return;
    }
    
    // 使用第一个可用相机
    QCameraInfo cameraInfo = cameras.first();
    qDebug() << "使用相机:" << cameraInfo.description();
    
    // 创建相机对象
    camera = new QCamera(cameraInfo, this);
    
    // 创建图像捕获对象
    imageCapture = new QCameraImageCapture(camera, this);
    
    // 连接信号槽
    
    // 设置取景器
    camera->setViewfinder(ui->widget_camera_stream); // 假设有一个QGraphicsView用于显示预览
    
    // 启动相机
    camera->start();
    qDebug() << "相机初始化完成";
}

//拍照按键
void EmployeeInfoManager::on_pushButton_capture_clicked()
{
    if (camera && imageCapture) {
        // 如果相机未启动，先启动
        if (camera->state() != QCamera::ActiveState) {
            camera->start();
        }
        // 捕获图像
        this->imageCapture->capture(QApplication::applicationDirPath() + "/captured_photo.jpg");
        qDebug() << "拍照请求已发送";
    } else {
        qDebug() << "相机未初始化";
        QMessageBox::warning(this, "警告", "相机未初始化！");
    }
}

void EmployeeInfoManager::on_pushButton_leave_page_clicked()
{

}
