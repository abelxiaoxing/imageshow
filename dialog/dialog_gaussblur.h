#ifndef SI_GAUSSIANBLURDIALOG_H
#define SI_GAUSSIANBLURDIALOG_H

#include <QDialog>

/**
 * @brief 高斯模糊参数设置对话框
 *
 * 提供高斯模糊算法的参数输入界面，包括半径和标准差设置。
 */

namespace Ui {
class GaussianBlurDialog;
}

class GaussianBlurDialog : public QDialog
{
    Q_OBJECT

public:
    explicit GaussianBlurDialog(QWidget *parent = nullptr);
    ~GaussianBlurDialog();

private:
    Ui::GaussianBlurDialog *ui;

signals:
    /**
     * @brief 发送高斯模糊参数信号
     * @param radius 模糊半径
     * @param sigma 标准差
     */
    void sendData(int radius, double sigma);

private slots:
    /**
     * @brief 确认按钮点击槽函数
     */
    void on_buttonOK_accepted();
};

#endif // SI_GAUSSIANBLURDIALOG_H
