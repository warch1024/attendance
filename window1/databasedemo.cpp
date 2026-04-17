#include "databasedemo.h"
#include "ui_databasedemo.h"
#include <QApplication>
#include <QDebug>
#include <QMessageBox>

DataBaseDemo::DataBaseDemo(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::DataBaseDemo) {
  ui->setupUi(this);
  // 安装数据库的驱动
  this->database = QSqlDatabase::addDatabase("QSQLITE");

  // 设置数据库文件的路径名
  this->database.setDatabaseName(QApplication::applicationDirPath() +
                                 "/book.db");

  // 打开数据库文件
  bool ret = this->database.open();
  if (!ret) {
    qDebug() << "打开数据库文件失败了";
    return;
  }

  // 创建图书表格
  QSqlQuery query(this->database);
  // 执行SQL语句
  ret = query.exec("create table if not exists booktable (name text, author "
                   "text, price float);");
  if (!ret) {
    qDebug() << "新建表格失败了";
    return;
  }
}

DataBaseDemo::~DataBaseDemo() { delete ui; }
// 插入表格条目
void DataBaseDemo::on_pushButton_add_book_clicked() {
  // 获取用户输入的图书信息
  QString name = ui->lineEdit_add_bookname->text();
  QString author = ui->lineEdit_add_book_author->text();
  QString price = ui->lineEdit_add_book_price->text();
  // 拼接得到插入语句
  QString cmd = QString("insert into booktable values ('%1','%2',%3);")
                    .arg(name)
                    .arg(author)
                    .arg(price);
  QSqlQuery query(database);
  // 执行SQL语句
  bool ret = query.exec(cmd);
  if (!ret) {
    qDebug() << "插入书籍信息失败了";
    return;
  }
  else {
    QMessageBox::information(this, "提示", "插入书籍信息成功");
  }
}
// 查询表格内容
void DataBaseDemo::on_pushButton_query_clicked() {
  QSqlQuery query(this->database);
  // 执行SQL语句
  bool ret = query.exec("select * from booktable");
  if (!ret) {
    qDebug() << "查询书籍信息失败了";
    return;
  }
  // 处理查询结果
  while (query.next()) {
    QString name = query.value(0).toString();
    QString author = query.value(1).toString();
    QString price = query.value(2).toString();
    qDebug() << "查询到的图书信息：" << name << author << price;
  }
  // 清空表格内容
  ui->tableWidget_query_result->clearContents();
  ui->tableWidget_query_result->setRowCount(0);
  ui->tableWidget_query_result->setColumnCount(3);
  QStringList headers;
  headers << "书名" << "作者" << "价格";
  ui->tableWidget_query_result->setHorizontalHeaderLabels(headers);
  // 设置表格列宽适应表格宽度
  ui->tableWidget_query_result->horizontalHeader()->setSectionResizeMode(
      QHeaderView::Stretch);
  // 遍历查询结果并填充到表格
  int row = 0;
  query.seek(-1); // 回到第一条记录之前
  while (query.next()) {
    ui->tableWidget_query_result->insertRow(row);
    ui->tableWidget_query_result->setItem(
        row, 0, new QTableWidgetItem(query.value(0).toString()));
    ui->tableWidget_query_result->setItem(
        row, 1, new QTableWidgetItem(query.value(1).toString()));
    ui->tableWidget_query_result->setItem(
        row, 2, new QTableWidgetItem(query.value(2).toString()));
    row++;
  }
}
// 返回主界面
void DataBaseDemo::on_pushButton_back_clicked() {
  // 先关闭窗口并显示父窗口（在删除任何对象之前）
  if (QWidget *parent = QWidget::parentWidget()) {
    parent->show(); // 再显示父窗口
    this->close();  // 先关闭当前窗口
  }
}

// 删除条目
void DataBaseDemo::on_pushButton_del_book_clicked() {
  // 获取用户输入的图书信息
  QString name = ui->lineEdit_del_book_name->text();
  QString author = ui->lineEdit_del_book_author->text();
  QString cmd;
  //删除语句
  if (name.isEmpty() && author.isEmpty()) {
    QMessageBox::warning(this, "警告", "请输入书名和作者");
    return;
  }
  else if (author.isEmpty()) {  // 同名图书全删除
    cmd = QString("delete from booktable where name='%1';").arg(name);
  }
  else {  // 同名同作者图书全删除
    cmd = QString("delete from booktable where name='%1' and author='%2';")
                    .arg(name)
                    .arg(author);
  }
  // 执行删除操作
  QSqlQuery query(database);
  // 执行SQL语句
  bool ret = query.exec(cmd);
  if (!ret) {
    qDebug() << "删除书籍信息失败了";
    return;
  }
  else {
    QMessageBox::information(this, "提示", "删除书籍信息成功");
  }
}
// 修改条目
void DataBaseDemo::on_pushButton_modify_book_clicked() {
  // 查询原始信息
  QString des_name = ui->lineEdit_modify_old_book_name->text();
  // 根据des_name查询数据库获取原始信息
  QSqlQuery query_select(this->database);
  QString select_cmd = QString("select * from booktable where name='%1';").arg(des_name);
  bool ret = query_select.exec(select_cmd);
  if (!ret || !query_select.next()) {
    QMessageBox::warning(this, "警告", "未找到指定的书籍");
    return;
  }
  QString old_author = query_select.value(1).toString();  // 旧作者
  QString old_price = query_select.value(2).toString();  // 旧价格
  // 获取用户输入的图书信息
  QString new_name = ui->lineEdit_modify_new_book_name->text();
  QString author = ui->lineEdit_modify_new_book_author->text();
  QString price = ui->lineEdit_modify_new_book_price->text();
  // 如果新名称为空，则使用旧名称
  if (new_name.isEmpty()) {
    new_name = des_name;
  }
  // 如果新作者为空，则使用旧作者
  if (author.isEmpty()) {
    author = old_author;
  }
  // 如果新价格为空，则使用旧价格
  if (price.isEmpty()) {
    price = old_price;
  }
  // 拼接得到修改语句
  QString cmd = QString("update booktable set name='%1',author='%2',price=%3 where name='%4';")
                    .arg(new_name)
                    .arg(author)
                    .arg(price)
                    .arg(des_name);
  QSqlQuery query(database);
  // 执行SQL语句
  ret = query.exec(cmd);
  if (!ret) {
    qDebug() << "修改书籍信息失败了";
    return;
  }
  else {
    QMessageBox::information(this, "提示", "修改书籍信息成功");
  }
}
