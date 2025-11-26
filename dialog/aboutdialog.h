#ifndef SI_ABOUTDIALOG_H
#define SI_ABOUTDIALOG_H

#include <QDialog>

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

private:
    Ui::AboutDialog *ui;
};

#endif // SI_ABOUTDIALOG_H
