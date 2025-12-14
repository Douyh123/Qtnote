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
#include<iostream>
Widget1::Widget1(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget1)
{
    ui->setupUi(this);
    this->setLayout(ui->verticalLayout);
    // 当 ui->textEdit 的文本发生变化时，调用 updateCharCountLabel() 槽函数
     connect(ui->textEdit, &QTextEdit::textChanged,
                this, &Widget1::updateCharCountLabelSlot);
    // 初始化时，调用一次更新 Label，确保显示0

     // 当光标位置变化时，调用 updateCursorPositionLabel() 槽函数
      connect(ui->textEdit, &QTextEdit::cursorPositionChanged,
                 this, &Widget1::updateCursorPositionLabel);
      // 初始化时调用一次，确保光标位置立即显示（例如 1, 1）
      updateCursorPositionLabel();

}

Widget1::~Widget1()
{
    delete ui;
}


void Widget1::on_btnsave_clicked()
{
    // 弹出“另存为”对话框，获取新的保存路径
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

        //  检查用户是否选择了新的文件路径
        if (newFilePath.isEmpty()) {
            qDebug() << "用户取消了另存为操作。";
            return; // 用户取消，直接退出
        }

        // 将 QTextEdit 的内容提取出来
        QString content = ui->textEdit->toPlainText();

        QFile file(newFilePath);

        //  尝试以 '写入' 模式打开新的文件
        if (file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {

            QTextStream out(&file);

            // 设置编码
           QTextCodec *codec = QTextCodec::codecForName("UTF-8");
            if (codec) {
                out.setCodec(codec);
            }

            //  将内容写入新的文件
            out << content;

            file.close();

            // 更新 currentFilePath
            // 另存为成功后，当前编辑的文件路径变为新的文件路径
            currentFilePath = newFilePath;

            // 弹出成功提示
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

}

void Widget1::on_btnopen_clicked()
{
    // 打开文件选择对话框，只允许选择 .txt 文件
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

            // 尝试以只读和文本模式打开文件
            if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {

                QTextStream in(&file);
                // =======================================================
                            // 设置 QTextStream 的编码为 UTF-8 ***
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

                // 4. 将读取到的内容设置给 QTextEdit 控件
                // QTextEdit 控件名为 textEdit
                if (ui->textEdit) {
                    ui->textEdit->setText(content);
                    qDebug() << "文件内容已成功显示在 QTextEdit 中。";
                } else {
                    qDebug() << "错误：未找到名为 'textEdit' 的 QTextEdit 控件。";
                }

                 // 刷新 QLabel 控件
                 updateCharCountLabelSlot();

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

void Widget1::updateCharCountLabelSlot()
{
    if (!ui->textEdit) {
            return;
        }

        // 获取 QTextEdit 中的所有文本内容
        QString content = ui->textEdit->toPlainText();

        // 统计字符数量
        int charCount = content.length();


        //  QLabel 控件名为 label_char_count
            if (ui->label_char_count) {
                // 将整数 count 转换为字符串，并设置 Label 文本
                // 示例格式： 字符数： 12345
                QString textToDisplay = QString("字符数： %1").arg(charCount);

                ui->label_char_count->setText(textToDisplay);

                qDebug() << "字符数 Label 已更新为: " << charCount;
            }
//        updateCharCountLabel(charCount);
}

void Widget1::updateCursorPositionLabel()
{
    if (!ui->textEdit || !ui->label_posation) {
            return;
        }

        // 获取当前的光标对象
        QTextCursor cursor = ui->textEdit->textCursor();

        //  获取行号
        // blockNumber() 返回的是光标所在 QTextDocumentBlock 的索引。
        // 由于索引从 0 开始，所以行号需要 + 1。
        int line = cursor.blockNumber() + 1;

        // 获取列号（光标在该行中的位置）
        // columnNumber() 返回的是光标在当前文本块（行）中的位置。
        // 同样，索引从 0 开始，所以列号需要 + 1。
        int column = cursor.columnNumber() + 1;

        // 格式化字符串并刷新 label_posation 控件
        // 格式示例： 行: 5 列: 12
        QString textToDisplay = QString("行: %1 列: %2").arg(line).arg(column);

        ui->label_posation->setText(textToDisplay);

        qDebug() << "光标位置已更新：行 " << line << ", 列 " << column;
}



