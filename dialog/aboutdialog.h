#ifndef SI_ABOUTDIALOG_H
#define SI_ABOUTDIALOG_H

#include <QDialog>
#include <QLabel>

/**
 * @brief 关于对话框类
 *
 * 显示应用程序的基本信息和版本号的对话框。
 */

namespace Ui {
class AboutDialog;
}

class AboutDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AboutDialog(QWidget *parent = nullptr);
    ~AboutDialog();

private slots:
    void on_pushButton_2_clicked();

    void on_pushButton_clicked();

    void on_pushButton_3_clicked();

private:
    Ui::AboutDialog *ui;
};

#endif // SI_ABOUTDIALOG_H
