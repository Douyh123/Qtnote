#include "widget1.h"
#include "ui_widget1.h"
#include <QFileDialog>
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QTextEdit>
#include <QTextCodec>
#include <QMessageBox>
Widget1::Widget1(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget1)
{
    ui->setupUi(this);
    this->setLayout(ui->verticalLayout);
}

Widget1::~Widget1()
{
    delete ui;
}


void Widget1::on_btnsave_clicked()
{
    // 1. 弹出“另存为”对话框，获取新的保存路径
        // 如果当前已经打开文件，使用当前文件路径作为默认路径
        // 否则，使用用户的主目录
        QString initialPath = currentFilePath.isEmpty() ? QDir::homePath() : currentFilePath;

        // getSaveFileName 负责让用户选择一个新的保存位置和文件名
        QString newFilePath = QFileDialog::getSaveFileName(
            this,
            "另存为",
            initialPath, // 默认打开路径或当前文件路径
            "Text Files (*.txt);;All Files (*.*)" // 过滤器不变
        );

        // 2. 检查用户是否选择了新的文件路径
        if (newFilePath.isEmpty()) {
            qDebug() << "用户取消了另存为操作。";
            return; // 用户取消，直接退出
        }

        // 3. 将 QTextEdit 的内容提取出来
        QString content = ui->textEdit->toPlainText();

        QFile file(newFilePath);

        // 4. 尝试以 '写入' 模式打开新的文件
        if (file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {

            QTextStream out(&file);

            // 设置编码
           QTextCodec *codec = QTextCodec::codecForName("UTF-8");
            if (codec) {
                out.setCodec(codec);
            }

            // 5. 将内容写入新的文件
            out << content;

            file.close();

            // 6. *** 关键：更新 currentFilePath ***
            // 另存为成功后，当前编辑的文件路径变为新的文件路径
            currentFilePath = newFilePath;

            // 7. 弹出成功提示
            QMessageBox::information(
                this,
                "另存为成功",
                QString("文件已成功另存为:\n%1").arg(newFilePath)
            );

            qDebug() << "文件另存为成功，新路径为: " << newFilePath;

        } else {
            // 8. 处理打开文件失败
            QMessageBox::critical(this, "另存为失败",
                                  QString("无法保存文件到 %1。\n错误信息: %2")
                                      .arg(newFilePath)
                                      .arg(file.errorString()));
        }

//    // 1. 检查是否有文件路径可用
//        if (currentFilePath.isEmpty()) {
//            QMessageBox::warning(this, "保存错误", "未打开任何文件，请先使用 '打开' 功能或 '另存为'。");
//            return;
//        }

//        // 2. 从 QTextEdit 获取当前文本内容
//        // 假设您的 QTextEdit 控件名为 textEdit
//        QString content = ui->textEdit->toPlainText();
//        QFile file(currentFilePath);

//        // 3. 尝试以 '写入'（WriteOnly）和 '文本'（Text）模式打开文件
//        // QIODevice::Truncate 会在写入前清空文件内容，实现覆盖保存
//        if (file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {

//            QTextStream out(&file);

//            // 4. 处理编码问题 (与您上次打开时的设置保持一致)
//            // 假设您的文件是 GBK 编码（根据您之前的描述）
//            QTextCodec *codec = QTextCodec::codecForName("UTF-8");
//            if (codec) {
//                out.setCodec(codec);
//            } else {
//                // 如果 GBK 不可用，回退到 UTF-8 (Qt 默认)
//                qDebug() << "警告：GBK 编码不可用，将使用默认编码写入。";
//            }

//            // 5. 将内容写入文件
//            out << content;

//            // 6. 关闭文件
//            file.close();
//            // =======================================================
//                    // *** 关键步骤：弹出“保存成功”的提示框 ***
//                    // =======================================================
//           QMessageBox::information(
//                        this,                 // 父窗口指针
//                        "保存成功",           // 窗口标题
//                        QString("文件已成功保存到:\n%1").arg(currentFilePath) // 提示内容
//                    );
//            qDebug() << "文件保存成功到: " << currentFilePath;
//            // 可以在状态栏显示成功信息
//            // QMessageBox::information(this, "保存成功", "文件已成功保存！");

//        } else {
//            // 7. 处理打开文件失败（如权限不足）
//            QMessageBox::critical(this, "保存失败",
//                                  QString("无法保存文件到 %1。\n错误信息: %2")
//                                      .arg(currentFilePath)
//                                      .arg(file.errorString()));
//        }
}

void Widget1::on_btnopen_clicked()
{
    // 1. 打开文件选择对话框，只允许选择 .txt 文件
        QString fileName = QFileDialog::getOpenFileName(
            this,
            "选择文本文件",
            QDir::homePath(),//默认打开文件的位置
            "Text Files (*.txt);"
         );

        // 检查用户是否选择了文件
        if (!fileName.isEmpty()) {
            qDebug() << "选中的文件路径是: " << fileName;
            this->currentFilePath = fileName;

            QFile file(fileName);

            // 2. 尝试以只读和文本模式打开文件
            if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {

                QTextStream in(&file);
                // =======================================================
                            // *** 关键修改：设置 QTextStream 的编码为 UTF-8 ***
                            // =======================================================
                QTextCodec *codec = QTextCodec::codecForName("UTF-8");
                if (codec) {
                                in.setCodec(codec);
                            } else {
                                qDebug() << "错误：系统不支持 UTF-8 编码。";
                            }

                // 3. 读取文件的全部内容到 QString 变量
                QString content = in.readAll();

                // 关闭文件
                file.close();

                // 4. *** 核心步骤：将读取到的内容设置给 QTextEdit 控件 ***
                // 假设您的 QTextEdit 控件名为 textEdit
                if (ui->textEdit) {
                    ui->textEdit->setText(content);
                    qDebug() << "文件内容已成功显示在 QTextEdit 中。";
                } else {
                    qDebug() << "错误：未找到名为 'textEdit' 的 QTextEdit 控件。";
                }

            } else {
                // 如果打开失败，打印错误信息
                qDebug() << "错误：无法打开文件进行读取。" << file.errorString();

                // 可以在界面上给用户一个提示，例如：
                // ui->textEdit->setText("无法打开文件：" + file.errorString());
            }

        } else {
            qDebug() << "用户取消了文件选择。";
        }
}
