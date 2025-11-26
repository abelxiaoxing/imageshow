#ifndef SI_MENU_H
#define SI_MENU_H

#include <QWidget>

// 前向声明
class MainWindow;
namespace Ui {
class Menu;
}

class Menu : public QWidget
{
    Q_OBJECT
public:
    explicit Menu(QWidget *parent = nullptr);
    ~Menu();

    //主函数调用 将主窗口给到子窗口
    void getWidget(MainWindow * pW)
    {
        wi = pW;
    }

signals:
    void brightnessRequested();
    void laplaceRequested();

public slots:
    void on_pushButton_luminance_gain_clicked();
private slots:
    void on_pushButton_R_Gain_clicked();

    void on_pushButton_B_Gain_clicked();

    void on_pushButton_light_color_temperature_clicked();

    void on_pushButton_sharpness_clicked();

    void on_pushButton_gamma_clicked();

    void on_pushButton_backlight_compensation_clicked();

    void on_pushButton_image_denoising_clicked();

    void on_pushButton_image_zooming_clicked();

    void on_pushButton_display_timestamp_clicked();

    void on_pushButton_time_display_clicked();

    void on_pushButton_photo_album_clicked();

    void on_pushButton_button_function_customization_clicked();

    void on_pushButton_language_settings_clicked();

    void on_pushButton_formatting_clicked();

    void on_pushButton_data_setting_clicked();

    void on_pushButton_factory_data_reset_clicked();

    void on_pushButton_device_information_clicked();

private:
    Ui::Menu *ui;
    MainWindow * wi;
};

#endif // SI_MENU_H
