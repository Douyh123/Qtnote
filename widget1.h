#ifndef WIDGET1_H
#define WIDGET1_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class Widget1; }
QT_END_NAMESPACE

class Widget1 : public QWidget
{
    Q_OBJECT

public:
    Widget1(QWidget *parent = nullptr);
    ~Widget1();

private slots:
    void on_btnsave_clicked();

    void on_btnopen_clicked();
    // 新增：用于接收 textChanged 信号的槽函数
    void updateCharCountLabelSlot();
    void updateCursorPositionLabel();

private:
    Ui::Widget1 *ui;
    //当前打开的文件路径
    QString currentFilePath;
};
#endif // WIDGET1_H
